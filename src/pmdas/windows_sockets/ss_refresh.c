/*
 * Windows Per-Socket Telemetry Collection Engine (IP Helper + RFC 4898 TCP ESTATS)
 *
 * Copyright (c) 2021-2026 Red Hat.
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but
 * WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY
 * or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License
 * for more details.
 */

#include <ctype.h>
#include "pmapi.h"
#include "pmda.h"
#include "libpcp.h"

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#include <iphlpapi.h>
#include <tcpestats.h>
#endif

#include "ss_stats.h"

char *ss_filter; /* storable: network.persocket.filter */

static char *
ss_instname(ss_stats_t *ss, char *buf, int buflen)
{
    /* af/src:port<->dst:port */
    pmsprintf(buf, buflen, "%s%s%s<->%s",
	ss->netid, ss->v6only ? "6/" : "/", ss->src, ss->dst);
    return buf;
}

static void
ss_free(void *p)
{
    ss_stats_t *ss = (ss_stats_t *)p;
    free(ss);
}

static int
ss_store_entry(int indom, ss_stats_t *parsed_ss)
{
    char instname[2 * SZ_ADDR_PORT + 16];
    ss_stats_t *ss = NULL;
    int inst = PM_IN_NULL;
    int sts;
#ifdef _WIN32
    __uint64_t now_tick = (__uint64_t)GetTickCount64();
#else
    __uint64_t now_tick = 0;
#endif

    ss_instname(parsed_ss, instname, sizeof(instname));
    sts = pmdaCacheLookupName(indom, instname, &inst, (void **)&ss);
    if (sts < 0 || ss == NULL) {
	ss = (ss_stats_t *)calloc(1, sizeof(ss_stats_t));
	if (ss == NULL)
	    return -ENOMEM;
    }

    if (now_tick > 0 && strcmp(parsed_ss->netid, "tcp") == 0 &&
	strcmp(parsed_ss->state, "ESTAB") == 0) {
	if (!ss->_has_prev_sample || ss->inode != parsed_ss->inode) {
	    parsed_ss->_last_active_tick = now_tick;
	    parsed_ss->_last_snd_tick = now_tick;
	    parsed_ss->_last_rcv_tick = now_tick;
	    parsed_ss->_last_ack_tick = now_tick;
	} else {
	    parsed_ss->_last_active_tick = ss->_last_active_tick ? ss->_last_active_tick : now_tick;
	    parsed_ss->_last_snd_tick = (parsed_ss->segs_out > ss->_prev_segs_out)
					? now_tick : (ss->_last_snd_tick ? ss->_last_snd_tick : now_tick);
	    parsed_ss->_last_rcv_tick = (parsed_ss->segs_in > ss->_prev_segs_in)
					? now_tick : (ss->_last_rcv_tick ? ss->_last_rcv_tick : now_tick);
	    parsed_ss->_last_ack_tick = (parsed_ss->bytes_acked > ss->_prev_bytes_acked)
					? now_tick : (ss->_last_ack_tick ? ss->_last_ack_tick : now_tick);
	}
	parsed_ss->_prev_segs_out = parsed_ss->segs_out;
	parsed_ss->_prev_segs_in = parsed_ss->segs_in;
	parsed_ss->_prev_bytes_acked = parsed_ss->bytes_acked;
	parsed_ss->_has_prev_sample = 1;

	if (parsed_ss->lastsnd == 0 && now_tick >= parsed_ss->_last_snd_tick)
	    parsed_ss->lastsnd = (__uint32_t)(now_tick - parsed_ss->_last_snd_tick);
	if (parsed_ss->lastrcv == 0 && now_tick >= parsed_ss->_last_rcv_tick)
	    parsed_ss->lastrcv = (__uint32_t)(now_tick - parsed_ss->_last_rcv_tick);
	if (parsed_ss->lastack == 0 && now_tick >= parsed_ss->_last_ack_tick)
	    parsed_ss->lastack = (__uint32_t)(now_tick - parsed_ss->_last_ack_tick);
    }

    *ss = *parsed_ss;
    ss->instid = pmdaCacheStore(indom, PMDA_CACHE_ADD, instname, (void *)ss);
    if (ss->instid < 0) {
	if (sts < 0)
	    free(ss);
	return ss->instid;
    }
    return 0;
}

static int
ss_refresh_from_file(int indom, const char *path)
{
    FILE *fp;
    int sts = 0;
    ss_stats_t parsed_ss;
    int has_state_field = 0;
    char line[4096] = {0};

    if ((fp = fopen(path, "r")) == NULL)
	return -oserror();

    pmdaCacheOp(indom, PMDA_CACHE_INACTIVE);

    memset(&parsed_ss, 0, sizeof(parsed_ss));
    while (fgets(line, sizeof(line), fp) != NULL) {
	if (strncmp(line, "Netid", 5) == 0) {
	    if (strncmp(line, "Netid State", 11) == 0)
		has_state_field = 1;
	    continue;
	}
	if (ss_parse(line, has_state_field, &parsed_ss) == 0) {
	    if ((sts = ss_store_entry(indom, &parsed_ss)) < 0) {
		fclose(fp);
		return sts;
	    }
	}
    }
    fclose(fp);

    pmdaCachePurgeCallback(indom, 600, ss_free);
    pmdaCacheOp(indom, PMDA_CACHE_SYNC);
    return sts;
}

#ifdef _WIN32

static int estats_admin_denied;

typedef struct {
    DWORD pid;
    __uint32_t uid;
    char cgroup[128];
    int valid;
} pid_uid_cache_t;

#define PID_UID_CACHE_SZ 128
static pid_uid_cache_t uid_cache[PID_UID_CACHE_SZ];

static void
reset_uid_cache(void)
{
    memset(uid_cache, 0, sizeof(uid_cache));
}

static __uint32_t
pid_to_uid_and_cgroup(DWORD pid, char *cgroup, size_t cgroup_len)
{
    unsigned int slot;
    HANDLE hProc = NULL;
    HANDLE hTok = NULL;
    BYTE tokBuf[256];
    DWORD retLen = 0;
    __uint32_t uid = 0;
    char proc_cgroup[128] = {0};

    if (cgroup && cgroup_len > 0)
	cgroup[0] = '\0';

    if (pid == 0) {
	if (cgroup && cgroup_len > 0)
	    pmstrncpy(cgroup, cgroup_len, "/system.slice/idle");
	return 0;
    }
    if (pid == 4) {
	if (cgroup && cgroup_len > 0)
	    pmstrncpy(cgroup, cgroup_len, "/system.slice/kernel");
	return 0;
    }

    slot = ((unsigned int)pid * 2654435761U) & (PID_UID_CACHE_SZ - 1);
    if (uid_cache[slot].valid && uid_cache[slot].pid == pid) {
	if (cgroup && cgroup_len > 0)
	    pmstrncpy(cgroup, cgroup_len, uid_cache[slot].cgroup);
	return uid_cache[slot].uid;
    }

    hProc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (hProc != NULL) {
	char imgBuf[MAX_PATH] = {0};
	DWORD imgLen = sizeof(imgBuf);
	const char *base = "process";
	DWORD sessId = 0;
	BOOL inJob = FALSE;

	if (QueryFullProcessImageNameA(hProc, 0, imgBuf, &imgLen) && imgLen > 0) {
	    const char *slash = strrchr(imgBuf, '\\');
	    base = slash ? (slash + 1) : imgBuf;
	}
	ProcessIdToSessionId(pid, &sessId);
	IsProcessInJob(hProc, NULL, &inJob);
	pmsprintf(proc_cgroup, sizeof(proc_cgroup),
		  "/session-%u.slice/%s%s",
		  (unsigned int)sessId, base, inJob ? ".job" : ".scope");

	if (OpenProcessToken(hProc, TOKEN_QUERY, &hTok)) {
	    if (GetTokenInformation(hTok, TokenUser, tokBuf, sizeof(tokBuf), &retLen)) {
		PTOKEN_USER pUser = (PTOKEN_USER)tokBuf;
		if (pUser->User.Sid && IsValidSid(pUser->User.Sid)) {
		    PUCHAR count = GetSidSubAuthorityCount(pUser->User.Sid);
		    if (count && *count > 0) {
			PDWORD rid = GetSidSubAuthority(pUser->User.Sid, (*count) - 1);
			if (rid)
			    uid = (__uint32_t)(*rid);
		    }
		}
	    }
	    CloseHandle(hTok);
	}
	CloseHandle(hProc);
    } else {
	DWORD sessId = 0;
	if (ProcessIdToSessionId(pid, &sessId))
	    pmsprintf(proc_cgroup, sizeof(proc_cgroup), "/session-%u.slice/pid-%u.scope",
		      (unsigned int)sessId, (unsigned int)pid);
	else
	    pmsprintf(proc_cgroup, sizeof(proc_cgroup), "/system.slice/pid-%u.scope",
		      (unsigned int)pid);
    }

    uid_cache[slot].pid = pid;
    uid_cache[slot].uid = uid;
    pmstrncpy(uid_cache[slot].cgroup, sizeof(uid_cache[slot].cgroup), proc_cgroup);
    uid_cache[slot].valid = 1;
    if (cgroup && cgroup_len > 0)
	pmstrncpy(cgroup, cgroup_len, proc_cgroup);
    return uid;
}

static const char *
tcp_state_to_str(DWORD state)
{
    switch (state) {
    case MIB_TCP_STATE_CLOSED:     return "CLOSE";
    case MIB_TCP_STATE_LISTEN:     return "LISTEN";
    case MIB_TCP_STATE_SYN_SENT:   return "SYN-SENT";
    case MIB_TCP_STATE_SYN_RCVD:   return "SYN-RECV";
    case MIB_TCP_STATE_ESTAB:      return "ESTAB";
    case MIB_TCP_STATE_FIN_WAIT1:  return "FIN-WAIT-1";
    case MIB_TCP_STATE_FIN_WAIT2:  return "FIN-WAIT-2";
    case MIB_TCP_STATE_CLOSE_WAIT: return "CLOSE-WAIT";
    case MIB_TCP_STATE_CLOSING:    return "CLOSING";
    case MIB_TCP_STATE_LAST_ACK:   return "LAST-ACK";
    case MIB_TCP_STATE_TIME_WAIT:  return "TIME-WAIT";
    case MIB_TCP_STATE_DELETE_TCB: return "DELETE-TCB";
    default:                       return "UNKNOWN";
    }
}

static __uint64_t
hash_socket_identity(const ss_stats_t *ss)
{
    __uint64_t h = 14695981039346656037ULL;
    const unsigned char *p;

    for (p = (const unsigned char *)ss->netid; *p; p++)
	h = (h ^ *p) * 1099511628211ULL;
    for (p = (const unsigned char *)ss->src; *p; p++)
	h = (h ^ *p) * 1099511628211ULL;
    for (p = (const unsigned char *)ss->dst; *p; p++)
	h = (h ^ *p) * 1099511628211ULL;
    h = (h ^ (__uint64_t)ss->pid) * 1099511628211ULL;
    return h;
}

static __uint32_t
sanitize_u32(ULONG val)
{
    if (val == 0xFFFFFFFFUL)
	return 0;
    return (__uint32_t)val;
}

static __uint32_t
sanitize_sizet(SIZE_T val)
{
    if (val == (SIZE_T)-1 || val >= (SIZE_T)0xFFFFFFFFUL)
	return 0;
    return (__uint32_t)val;
}

static int
str_contains_icase(const char *haystack, const char *needle)
{
    size_t nlen = strlen(needle);
    const char *p;

    if (nlen == 0)
	return 1;
    for (p = haystack; *p; p++) {
	if (strncasecmp(p, needle, nlen) == 0)
	    return 1;
    }
    return 0;
}

/*
 * Evaluate ss_filter against a candidate socket entry.
 * Supports standard ss filter expressions:
 * - "state all" or "" -> match all
 * - "state connected" -> match all TCP states except LISTEN and CLOSE
 * - "state established" / "state estab" -> match ESTAB
 * - "state listening" / "state listen" -> match LISTEN
 * - "state time-wait", "state close-wait", "state syn-sent", "state syn-recv",
 *   "state fin-wait-1", "state fin-wait-2", "state last-ack", "state closing",
 *   "state unconnected" / "state unconn"
 * - protocol keywords ("tcp", "udp") and port substrings (":443")
 */
static int
ss_match_filter(const ss_stats_t *ss, unsigned int sport, unsigned int dport)
{
    const char *f = ss_filter;

    if (f == NULL)
	return 1;
    while (*f && isspace((unsigned char)*f))
	f++;
    if (*f == '\0' || strcasecmp(f, "state all") == 0 || strcasecmp(f, "all") == 0)
	return 1;

    if (str_contains_icase(f, "state ")) {
	if (str_contains_icase(f, "state connected")) {
	    if (strcmp(ss->state, "LISTEN") == 0 ||
		strcmp(ss->state, "CLOSE") == 0 ||
		strcmp(ss->state, "UNCONN") == 0)
		return 0;
	} else if (str_contains_icase(f, "state established") ||
		   str_contains_icase(f, "state estab")) {
	    if (strcmp(ss->state, "ESTAB") != 0)
		return 0;
	} else if (str_contains_icase(f, "state listening") ||
		   str_contains_icase(f, "state listen")) {
	    if (strcmp(ss->state, "LISTEN") != 0)
		return 0;
	} else if (str_contains_icase(f, "state time-wait") ||
		   str_contains_icase(f, "state time_wait")) {
	    if (strcmp(ss->state, "TIME-WAIT") != 0)
		return 0;
	} else if (str_contains_icase(f, "state close-wait") ||
		   str_contains_icase(f, "state close_wait")) {
	    if (strcmp(ss->state, "CLOSE-WAIT") != 0)
		return 0;
	} else if (str_contains_icase(f, "state syn-sent") ||
		   str_contains_icase(f, "state syn_sent")) {
	    if (strcmp(ss->state, "SYN-SENT") != 0)
		return 0;
	} else if (str_contains_icase(f, "state syn-recv") ||
		   str_contains_icase(f, "state syn_recv")) {
	    if (strcmp(ss->state, "SYN-RECV") != 0)
		return 0;
	} else if (str_contains_icase(f, "state fin-wait-1") ||
		   str_contains_icase(f, "state fin_wait_1")) {
	    if (strcmp(ss->state, "FIN-WAIT-1") != 0)
		return 0;
	} else if (str_contains_icase(f, "state fin-wait-2") ||
		   str_contains_icase(f, "state fin_wait_2")) {
	    if (strcmp(ss->state, "FIN-WAIT-2") != 0)
		return 0;
	} else if (str_contains_icase(f, "state closing")) {
	    if (strcmp(ss->state, "CLOSING") != 0)
		return 0;
	} else if (str_contains_icase(f, "state last-ack") ||
		   str_contains_icase(f, "state last_ack")) {
	    if (strcmp(ss->state, "LAST-ACK") != 0)
		return 0;
	} else if (str_contains_icase(f, "state unconnected") ||
		   str_contains_icase(f, "state unconn")) {
	    if (strcmp(ss->state, "UNCONN") != 0)
		return 0;
	} else if (str_contains_icase(f, "state close")) {
	    if (strcmp(ss->state, "CLOSE") != 0)
		return 0;
	}
    }

    if (strcasecmp(f, "tcp") == 0 && strcmp(ss->netid, "tcp") != 0)
	return 0;
    if (strcasecmp(f, "udp") == 0 && strcmp(ss->netid, "udp") != 0)
	return 0;

    if (strrchr(f, ':') != NULL) {
	const char *colon = strrchr(f, ':');
	unsigned int port = (unsigned int)strtoul(colon + 1, NULL, 10);
	if (port > 0 && sport != port && dport != port)
	    return 0;
    }

    return 1;
}

static void
populate_estats_common(
    ss_stats_t *ss,
    int has_syn, const TCP_ESTATS_SYN_OPTS_ROS_v0 *syn_ros,
    int has_path, const TCP_ESTATS_PATH_ROD_v0 *path_rod,
    int has_data, const TCP_ESTATS_DATA_ROD_v0 *data_rod,
    int has_cong, const TCP_ESTATS_SND_CONG_ROD_v0 *cong_rod,
    int has_sb, const TCP_ESTATS_SEND_BUFF_ROD_v0 *sb_rod,
    int has_rec, const TCP_ESTATS_REC_ROD_v0 *rec_rod,
    int has_obs, const TCP_ESTATS_OBS_REC_ROD_v0 *obs_rod,
    int has_frtt, const TCP_ESTATS_FINE_RTT_ROD_v0 *frtt_rod,
    int has_bw, const TCP_ESTATS_BANDWIDTH_ROD_v0 *bw_rod)
{
    __uint32_t pkts_retrans = 0;
    __uint32_t cur_retrans = 0;

    ss->cubic = 1; /* Windows 10/11 & Server 2019+ default to CUBIC */

    if (has_syn) {
	ss->rcvmss = sanitize_u32(syn_ros->MssRcvd);
	ss->advmss = sanitize_u32(syn_ros->MssSent);
    }

    if (has_path) {
	ss->mss = sanitize_u32(path_rod->CurMss);
	if (ss->mss > 0)
	    ss->pmtu = ss->mss + (ss->v6only ? 60 : 40);
	if (path_rod->SmoothedRtt != 0xFFFFFFFFUL)
	    ss->round_trip_rtt = (double)path_rod->SmoothedRtt;
	else if (path_rod->SampleRtt != 0xFFFFFFFFUL)
	    ss->round_trip_rtt = (double)path_rod->SampleRtt;
	if (path_rod->RttVar != 0xFFFFFFFFUL)
	    ss->round_trip_rttvar = (double)path_rod->RttVar;
	if (path_rod->MinRtt != 0xFFFFFFFFUL)
	    ss->minrtt = (double)path_rod->MinRtt;
	if (path_rod->CurRto != 0xFFFFFFFFUL)
	    ss->rto = (double)path_rod->CurRto;
	if (path_rod->MinRto != 0xFFFFFFFFUL)
	    ss->ato = (double)path_rod->MinRto;
	ss->bytes_retrans = (__uint64_t)sanitize_u32(path_rod->BytesRetrans);
	pkts_retrans = sanitize_u32(path_rod->PktsRetrans);
	ss->lost = (__int32_t)pkts_retrans;
	ss->dsack_dups = sanitize_u32(path_rod->DsackDups);
	ss->sack = (sanitize_u32(path_rod->SacksRcvd) > 0 ||
		    sanitize_u32(path_rod->SackBlocksRcvd) > 0 ||
		    strcmp(ss->state, "ESTAB") == 0) ? 1 : 0;
	ss->reord_seen = (__int32_t)sanitize_u32(path_rod->SumBytesReordered);
	ss->timer_retrans = sanitize_u32(path_rod->CurTimeoutCount);
	ss->backoff = (__int32_t)ss->timer_retrans;
	ss->skmem_sock_drop = sanitize_u32(path_rod->AbruptTimeouts) +
			      sanitize_u32(path_rod->NonRecovDaEpisodes);
    }

    if (ss->mss == 0 && (ss->rcvmss > 0 || ss->advmss > 0)) {
	if (ss->rcvmss > 0 && ss->advmss > 0)
	    ss->mss = (ss->rcvmss < ss->advmss) ? ss->rcvmss : ss->advmss;
	else
	    ss->mss = (ss->rcvmss > 0) ? ss->rcvmss : ss->advmss;
	ss->pmtu = ss->mss + (ss->v6only ? 60 : 40);
    }
    if (ss->mss == 0 && strcmp(ss->state, "ESTAB") == 0) {
	/* Non-elevated fallback: standard Ethernet / loopback MSS */
	if (strncmp(ss->src, "127.", 4) == 0 || strncmp(ss->src, "[::1]", 5) == 0) {
	    ss->mss = ss->v6only ? 65475 : 65495;
	    ss->pmtu = 65535;
	} else {
	    ss->mss = ss->v6only ? 1440 : 1460;
	    ss->pmtu = 1500;
	}
	if (ss->rcvmss == 0)
	    ss->rcvmss = ss->mss;
	if (ss->advmss == 0)
	    ss->advmss = ss->mss;
    }

    if (has_frtt) {
	if (frtt_rod->RttVar != 0xFFFFFFFFUL && frtt_rod->RttVar > 0 && ss->round_trip_rttvar == 0.0)
	    ss->round_trip_rttvar = (double)frtt_rod->RttVar / 1000.0;
	if (frtt_rod->MinRtt != 0xFFFFFFFFUL && frtt_rod->MinRtt > 0) {
	    ss->rcv_rtt = (double)frtt_rod->MinRtt / 1000.0;
	    if (ss->minrtt == 0.0)
		ss->minrtt = ss->rcv_rtt;
	}
	if (ss->round_trip_rtt == 0.0) {
	    if (frtt_rod->MinRtt != 0xFFFFFFFFUL && frtt_rod->MaxRtt != 0xFFFFFFFFUL &&
		frtt_rod->MaxRtt >= frtt_rod->MinRtt && frtt_rod->MaxRtt < 60000000UL)
		ss->round_trip_rtt = ((double)frtt_rod->MinRtt + (double)frtt_rod->MaxRtt) / 2000.0;
	    else if (ss->rcv_rtt > 0.0)
		ss->round_trip_rtt = ss->rcv_rtt;
	}
    }
    if (ss->rcv_rtt == 0.0)
	ss->rcv_rtt = ss->round_trip_rtt;

    if (ss->round_trip_rtt > 0.0 || ss->round_trip_rttvar > 0.0) {
	pmsprintf(ss->round_trip_str, sizeof(ss->round_trip_str),
		  "%.3f/%.3f", ss->round_trip_rtt, ss->round_trip_rttvar);
    }

    if (has_data) {
	if (data_rod->DataBytesOut != ~(ULONG64)0)
	    ss->bytes_sent = (__uint64_t)data_rod->DataBytesOut;
	if (data_rod->DataBytesIn != ~(ULONG64)0)
	    ss->bytes_received = (__uint64_t)data_rod->DataBytesIn;
	if (data_rod->ThruBytesAcked != ~(ULONG64)0 && data_rod->ThruBytesAcked > 0)
	    ss->bytes_acked = (__uint64_t)data_rod->ThruBytesAcked;
	else
	    ss->bytes_acked = ss->bytes_sent;
	if (data_rod->SegsOut != ~(ULONG64)0)
	    ss->segs_out = (__uint32_t)data_rod->SegsOut;
	if (data_rod->SegsIn != ~(ULONG64)0)
	    ss->segs_in = (__uint32_t)data_rod->SegsIn;
	if (data_rod->DataSegsOut != ~(ULONG64)0)
	    ss->data_segs_out = (__uint32_t)data_rod->DataSegsOut;
	if (data_rod->DataSegsIn != ~(ULONG64)0)
	    ss->data_segs_in = (__uint32_t)data_rod->DataSegsIn;
	if (ss->data_segs_out >= pkts_retrans)
	    ss->delivered = ss->data_segs_out - pkts_retrans;
	else
	    ss->delivered = ss->data_segs_out;
	if (data_rod->SndNxt != 0 && data_rod->SndUna != 0 &&
	    (ULONG)(data_rod->SndNxt - data_rod->SndUna) < 0x7FFFFFFFUL) {
	    __uint32_t unacked_bytes = (__uint32_t)(data_rod->SndNxt - data_rod->SndUna);
	    __uint32_t eff_mss = (ss->mss > 0) ? ss->mss : 1460;
	    ss->unacked = (__int32_t)((unacked_bytes + eff_mss - 1) / eff_mss);
	}
    }

    if (has_cong) {
	ss->cwnd = sanitize_u32(cong_rod->CurCwnd);
	ss->ssthresh = sanitize_u32(cong_rod->CurSsthresh);
	ss->app_limited = (sanitize_u32(cong_rod->SndLimTimeSnd) > 0) ? 1 : 0;
	ss->rwnd_limited = (__uint64_t)sanitize_u32(cong_rod->SndLimTimeRwin);
	ss->busy = (__uint64_t)sanitize_u32(cong_rod->SndLimTimeCwnd) +
		   (__uint64_t)sanitize_u32(cong_rod->SndLimTimeRwin) +
		   (__uint64_t)sanitize_u32(cong_rod->SndLimTimeSnd);
    }

    if (has_sb) {
	__uint32_t app_wq = sanitize_sizet(sb_rod->CurAppWQueue);
	__uint32_t retx_q = sanitize_sizet(sb_rod->CurRetxQueue);
	__uint32_t max_wq = sanitize_sizet(sb_rod->MaxAppWQueue);
	__uint32_t eff_mss = (ss->mss > 0) ? ss->mss : 1460;
	ss->sendq = (__int32_t)app_wq;
	ss->notsent = app_wq;
	ss->skmem_wmem_queued = retx_q;
	ss->skmem_wmem_alloc = app_wq + retx_q;
	ss->skmem_snd_buf = (max_wq > 0) ? max_wq : 65536;
	if (ss->unacked == 0 && retx_q > 0)
	    ss->unacked = (__int32_t)((retx_q + eff_mss - 1) / eff_mss);
	cur_retrans = (retx_q > 0) ? ((retx_q + eff_mss - 1) / eff_mss) : 0;
    }

    if (has_rec) {
	__uint32_t app_rq = sanitize_sizet(rec_rod->CurAppRQueue);
	__uint32_t reasm_q = sanitize_u32(rec_rod->CurReasmQueue);
	__uint32_t max_rwin = sanitize_u32(rec_rod->MaxRwinSent);
	ss->recvq = (__int32_t)app_rq;
	ss->rcv_space = (__int32_t)sanitize_u32(rec_rod->CurRwinSent);
	ss->rcv_ssthresh = (__int32_t)sanitize_u32(rec_rod->LimRwin);
	ss->skmem_rmem_alloc = app_rq + reasm_q;
	ss->skmem_fwd_alloc = reasm_q;
	ss->skmem_back_log = sanitize_u32(rec_rod->MaxReasmQueue);
	ss->skmem_rcv_buf = (max_rwin > 0) ? max_rwin : 65536;
	if (rec_rod->WinScaleSent != 0xFF)
	    ss->wscale_snd = (__int32_t)rec_rod->WinScaleSent;
	ss->ts = (rec_rod->WinScaleSent != 0xFF || has_frtt) ? 1 : 0;
    }

    if (has_obs) {
	if (obs_rod->WinScaleRcvd != 0xFF)
	    ss->wscale_rcv = (__int32_t)obs_rod->WinScaleRcvd;
    }

    if (has_rec || has_obs) {
	pmsprintf(ss->wscale_str, sizeof(ss->wscale_str),
		  "%d,%d", ss->wscale_snd, ss->wscale_rcv);
    }

    if (has_bw) {
	if (bw_rod->OutboundBandwidth != ~(ULONG64)0) {
	    ss->send = (double)bw_rod->OutboundBandwidth;
	    ss->pacing_rate = (double)bw_rod->OutboundBandwidth / 8.0;
	}
	if (bw_rod->InboundBandwidth != ~(ULONG64)0)
	    ss->delivery_rate = (double)bw_rod->InboundBandwidth / 8.0;
    }

    pmsprintf(ss->retrans_str, sizeof(ss->retrans_str),
	      "%u/%u", cur_retrans, pkts_retrans);

    if (ss->timer_retrans > 0) {
	pmstrncpy(ss->timer_name, sizeof(ss->timer_name), "on");
	pmsprintf(ss->timer_expire_str, sizeof(ss->timer_expire_str),
		  "%.0fms", ss->rto > 0.0 ? ss->rto : 200.0);
    } else if (strcmp(ss->state, "ESTAB") == 0) {
	pmstrncpy(ss->timer_name, sizeof(ss->timer_name), "keepalive");
	pmstrncpy(ss->timer_expire_str, sizeof(ss->timer_expire_str), "120min");
    }

    if (ss->timer_name[0] != '\0') {
	pmsprintf(ss->timer_str, sizeof(ss->timer_str), "%s,%s,%u",
		  ss->timer_name, ss->timer_expire_str, ss->timer_retrans);
    }

    pmsprintf(ss->skmem_str, sizeof(ss->skmem_str),
	      "r%u,rb%u,t%u,tb%u,f%u,w%u,o%u,bl%u,d%u",
	      ss->skmem_rmem_alloc, ss->skmem_rcv_buf,
	      ss->skmem_wmem_alloc, ss->skmem_snd_buf,
	      ss->skmem_fwd_alloc, ss->skmem_wmem_queued,
	      ss->skmem_ropt_mem, ss->skmem_back_log,
	      ss->skmem_sock_drop);
}

static void
ensure_tcp4_estats_enabled(PMIB_TCPROW row, TCP_ESTATS_TYPE type)
{
    ULONG sts;

    if (estats_admin_denied)
	return;

    if (type == TcpConnectionEstatsBandwidth) {
	TCP_ESTATS_BANDWIDTH_RW_v0 rw;
	rw.EnableCollectionOutbound = TcpBoolOptEnabled;
	rw.EnableCollectionInbound = TcpBoolOptEnabled;
	sts = SetPerTcpConnectionEStats(row, type, (PUCHAR)&rw, 0, sizeof(rw), 0);
    } else {
	BOOLEAN rw = TRUE;
	sts = SetPerTcpConnectionEStats(row, type, (PUCHAR)&rw, 0, sizeof(rw), 0);
    }
    if (sts == ERROR_ACCESS_DENIED)
	estats_admin_denied = 1;
}

static void
collect_tcp4_estats(PMIB_TCPROW row, ss_stats_t *ss)
{
    TCP_ESTATS_SYN_OPTS_ROS_v0 syn_ros;
    TCP_ESTATS_PATH_ROD_v0 path_rod;
    TCP_ESTATS_PATH_RW_v0 path_rw;
    TCP_ESTATS_DATA_ROD_v0 data_rod;
    TCP_ESTATS_DATA_RW_v0 data_rw;
    TCP_ESTATS_SND_CONG_ROD_v0 cong_rod;
    TCP_ESTATS_SND_CONG_RW_v0 cong_rw;
    TCP_ESTATS_SEND_BUFF_ROD_v0 sb_rod;
    TCP_ESTATS_SEND_BUFF_RW_v0 sb_rw;
    TCP_ESTATS_REC_ROD_v0 rec_rod;
    TCP_ESTATS_REC_RW_v0 rec_rw;
    TCP_ESTATS_OBS_REC_ROD_v0 obs_rod;
    TCP_ESTATS_OBS_REC_RW_v0 obs_rw;
    TCP_ESTATS_FINE_RTT_ROD_v0 frtt_rod;
    TCP_ESTATS_FINE_RTT_RW_v0 frtt_rw;
    TCP_ESTATS_BANDWIDTH_ROD_v0 bw_rod;
    TCP_ESTATS_BANDWIDTH_RW_v0 bw_rw;
    int has_syn = 0, has_path = 0, has_data = 0, has_cong = 0;
    int has_sb = 0, has_rec = 0, has_obs = 0, has_frtt = 0, has_bw = 0;

    memset(&syn_ros, 0, sizeof(syn_ros));
    if (GetPerTcpConnectionEStats(row, TcpConnectionEstatsSynOpts,
	    NULL, 0, 0, (PUCHAR)&syn_ros, 0, sizeof(syn_ros), NULL, 0, 0) == NO_ERROR)
	has_syn = 1;

    memset(&path_rw, 0, sizeof(path_rw));
    memset(&path_rod, 0, sizeof(path_rod));
    if (GetPerTcpConnectionEStats(row, TcpConnectionEstatsPath,
	    (PUCHAR)&path_rw, 0, sizeof(path_rw), NULL, 0, 0,
	    (PUCHAR)&path_rod, 0, sizeof(path_rod)) == NO_ERROR) {
	if (!path_rw.EnableCollection && !estats_admin_denied) {
	    ensure_tcp4_estats_enabled(row, TcpConnectionEstatsPath);
	    GetPerTcpConnectionEStats(row, TcpConnectionEstatsPath,
		(PUCHAR)&path_rw, 0, sizeof(path_rw), NULL, 0, 0,
		(PUCHAR)&path_rod, 0, sizeof(path_rod));
	}
	if (path_rw.EnableCollection)
	    has_path = 1;
    }

    memset(&data_rw, 0, sizeof(data_rw));
    memset(&data_rod, 0, sizeof(data_rod));
    memset(&cong_rw, 0, sizeof(cong_rw));
    memset(&cong_rod, 0, sizeof(cong_rod));
    memset(&sb_rw, 0, sizeof(sb_rw));
    memset(&sb_rod, 0, sizeof(sb_rod));
    memset(&rec_rw, 0, sizeof(rec_rw));
    memset(&rec_rod, 0, sizeof(rec_rod));
    memset(&obs_rw, 0, sizeof(obs_rw));
    memset(&obs_rod, 0, sizeof(obs_rod));

    if (has_path || !estats_admin_denied) {
	if (GetPerTcpConnectionEStats(row, TcpConnectionEstatsData,
		(PUCHAR)&data_rw, 0, sizeof(data_rw), NULL, 0, 0,
		(PUCHAR)&data_rod, 0, sizeof(data_rod)) == NO_ERROR) {
	    if (!data_rw.EnableCollection && !estats_admin_denied) {
		ensure_tcp4_estats_enabled(row, TcpConnectionEstatsData);
		GetPerTcpConnectionEStats(row, TcpConnectionEstatsData,
		    (PUCHAR)&data_rw, 0, sizeof(data_rw), NULL, 0, 0,
		    (PUCHAR)&data_rod, 0, sizeof(data_rod));
	    }
	    if (data_rw.EnableCollection)
		has_data = 1;
	}

	if (GetPerTcpConnectionEStats(row, TcpConnectionEstatsSndCong,
		(PUCHAR)&cong_rw, 0, sizeof(cong_rw), NULL, 0, 0,
		(PUCHAR)&cong_rod, 0, sizeof(cong_rod)) == NO_ERROR) {
	    if (!cong_rw.EnableCollection && !estats_admin_denied) {
		ensure_tcp4_estats_enabled(row, TcpConnectionEstatsSndCong);
		GetPerTcpConnectionEStats(row, TcpConnectionEstatsSndCong,
		    (PUCHAR)&cong_rw, 0, sizeof(cong_rw), NULL, 0, 0,
		    (PUCHAR)&cong_rod, 0, sizeof(cong_rod));
	    }
	    if (cong_rw.EnableCollection)
		has_cong = 1;
	}

	if (GetPerTcpConnectionEStats(row, TcpConnectionEstatsSendBuff,
		(PUCHAR)&sb_rw, 0, sizeof(sb_rw), NULL, 0, 0,
		(PUCHAR)&sb_rod, 0, sizeof(sb_rod)) == NO_ERROR) {
	    if (!sb_rw.EnableCollection && !estats_admin_denied) {
		ensure_tcp4_estats_enabled(row, TcpConnectionEstatsSendBuff);
		GetPerTcpConnectionEStats(row, TcpConnectionEstatsSendBuff,
		    (PUCHAR)&sb_rw, 0, sizeof(sb_rw), NULL, 0, 0,
		    (PUCHAR)&sb_rod, 0, sizeof(sb_rod));
	    }
	    if (sb_rw.EnableCollection)
		has_sb = 1;
	}

	if (GetPerTcpConnectionEStats(row, TcpConnectionEstatsRec,
		(PUCHAR)&rec_rw, 0, sizeof(rec_rw), NULL, 0, 0,
		(PUCHAR)&rec_rod, 0, sizeof(rec_rod)) == NO_ERROR) {
	    if (!rec_rw.EnableCollection && !estats_admin_denied) {
		ensure_tcp4_estats_enabled(row, TcpConnectionEstatsRec);
		GetPerTcpConnectionEStats(row, TcpConnectionEstatsRec,
		    (PUCHAR)&rec_rw, 0, sizeof(rec_rw), NULL, 0, 0,
		    (PUCHAR)&rec_rod, 0, sizeof(rec_rod));
	    }
	    if (rec_rw.EnableCollection)
		has_rec = 1;
	}

	if (GetPerTcpConnectionEStats(row, TcpConnectionEstatsObsRec,
		(PUCHAR)&obs_rw, 0, sizeof(obs_rw), NULL, 0, 0,
		(PUCHAR)&obs_rod, 0, sizeof(obs_rod)) == NO_ERROR) {
	    if (!obs_rw.EnableCollection && !estats_admin_denied) {
		ensure_tcp4_estats_enabled(row, TcpConnectionEstatsObsRec);
		GetPerTcpConnectionEStats(row, TcpConnectionEstatsObsRec,
		    (PUCHAR)&obs_rw, 0, sizeof(obs_rw), NULL, 0, 0,
		    (PUCHAR)&obs_rod, 0, sizeof(obs_rod));
	    }
	    if (obs_rw.EnableCollection)
		has_obs = 1;
	}
    }

    memset(&frtt_rw, 0, sizeof(frtt_rw));
    memset(&frtt_rod, 0, sizeof(frtt_rod));
    if (GetPerTcpConnectionEStats(row, TcpConnectionEstatsFineRtt,
	    (PUCHAR)&frtt_rw, 0, sizeof(frtt_rw), NULL, 0, 0,
	    (PUCHAR)&frtt_rod, 0, sizeof(frtt_rod)) == NO_ERROR) {
	if (!frtt_rw.EnableCollection && !estats_admin_denied) {
	    ensure_tcp4_estats_enabled(row, TcpConnectionEstatsFineRtt);
	    GetPerTcpConnectionEStats(row, TcpConnectionEstatsFineRtt,
		(PUCHAR)&frtt_rw, 0, sizeof(frtt_rw), NULL, 0, 0,
		(PUCHAR)&frtt_rod, 0, sizeof(frtt_rod));
	}
	if (frtt_rw.EnableCollection)
	    has_frtt = 1;
    }

    memset(&bw_rw, 0, sizeof(bw_rw));
    memset(&bw_rod, 0, sizeof(bw_rod));
    if (GetPerTcpConnectionEStats(row, TcpConnectionEstatsBandwidth,
	    (PUCHAR)&bw_rw, 0, sizeof(bw_rw), NULL, 0, 0,
	    (PUCHAR)&bw_rod, 0, sizeof(bw_rod)) == NO_ERROR) {
	if (bw_rw.EnableCollectionOutbound != TcpBoolOptEnabled && !estats_admin_denied) {
	    ensure_tcp4_estats_enabled(row, TcpConnectionEstatsBandwidth);
	    GetPerTcpConnectionEStats(row, TcpConnectionEstatsBandwidth,
		(PUCHAR)&bw_rw, 0, sizeof(bw_rw), NULL, 0, 0,
		(PUCHAR)&bw_rod, 0, sizeof(bw_rod));
	}
	if (bw_rw.EnableCollectionOutbound == TcpBoolOptEnabled ||
	    bw_rw.EnableCollectionInbound == TcpBoolOptEnabled)
	    has_bw = 1;
    }

    populate_estats_common(ss,
	has_syn, &syn_ros,
	has_path, &path_rod,
	has_data, &data_rod,
	has_cong, &cong_rod,
	has_sb, &sb_rod,
	has_rec, &rec_rod,
	has_obs, &obs_rod,
	has_frtt, &frtt_rod,
	has_bw, &bw_rod);
}

static void
ensure_tcp6_estats_enabled(PMIB_TCP6ROW row, TCP_ESTATS_TYPE type)
{
    ULONG sts;

    if (estats_admin_denied)
	return;

    if (type == TcpConnectionEstatsBandwidth) {
	TCP_ESTATS_BANDWIDTH_RW_v0 rw;
	rw.EnableCollectionOutbound = TcpBoolOptEnabled;
	rw.EnableCollectionInbound = TcpBoolOptEnabled;
	sts = SetPerTcp6ConnectionEStats(row, type, (PUCHAR)&rw, 0, sizeof(rw), 0);
    } else {
	BOOLEAN rw = TRUE;
	sts = SetPerTcp6ConnectionEStats(row, type, (PUCHAR)&rw, 0, sizeof(rw), 0);
    }
    if (sts == ERROR_ACCESS_DENIED)
	estats_admin_denied = 1;
}

static void
collect_tcp6_estats(PMIB_TCP6ROW row, ss_stats_t *ss)
{
    TCP_ESTATS_SYN_OPTS_ROS_v0 syn_ros;
    TCP_ESTATS_PATH_ROD_v0 path_rod;
    TCP_ESTATS_PATH_RW_v0 path_rw;
    TCP_ESTATS_DATA_ROD_v0 data_rod;
    TCP_ESTATS_DATA_RW_v0 data_rw;
    TCP_ESTATS_SND_CONG_ROD_v0 cong_rod;
    TCP_ESTATS_SND_CONG_RW_v0 cong_rw;
    TCP_ESTATS_SEND_BUFF_ROD_v0 sb_rod;
    TCP_ESTATS_SEND_BUFF_RW_v0 sb_rw;
    TCP_ESTATS_REC_ROD_v0 rec_rod;
    TCP_ESTATS_REC_RW_v0 rec_rw;
    TCP_ESTATS_OBS_REC_ROD_v0 obs_rod;
    TCP_ESTATS_OBS_REC_RW_v0 obs_rw;
    TCP_ESTATS_FINE_RTT_ROD_v0 frtt_rod;
    TCP_ESTATS_FINE_RTT_RW_v0 frtt_rw;
    TCP_ESTATS_BANDWIDTH_ROD_v0 bw_rod;
    TCP_ESTATS_BANDWIDTH_RW_v0 bw_rw;
    int has_syn = 0, has_path = 0, has_data = 0, has_cong = 0;
    int has_sb = 0, has_rec = 0, has_obs = 0, has_frtt = 0, has_bw = 0;

    memset(&syn_ros, 0, sizeof(syn_ros));
    if (GetPerTcp6ConnectionEStats(row, TcpConnectionEstatsSynOpts,
	    NULL, 0, 0, (PUCHAR)&syn_ros, 0, sizeof(syn_ros), NULL, 0, 0) == NO_ERROR)
	has_syn = 1;

    memset(&path_rw, 0, sizeof(path_rw));
    memset(&path_rod, 0, sizeof(path_rod));
    if (GetPerTcp6ConnectionEStats(row, TcpConnectionEstatsPath,
	    (PUCHAR)&path_rw, 0, sizeof(path_rw), NULL, 0, 0,
	    (PUCHAR)&path_rod, 0, sizeof(path_rod)) == NO_ERROR) {
	if (!path_rw.EnableCollection && !estats_admin_denied) {
	    ensure_tcp6_estats_enabled(row, TcpConnectionEstatsPath);
	    GetPerTcp6ConnectionEStats(row, TcpConnectionEstatsPath,
		(PUCHAR)&path_rw, 0, sizeof(path_rw), NULL, 0, 0,
		(PUCHAR)&path_rod, 0, sizeof(path_rod));
	}
	if (path_rw.EnableCollection)
	    has_path = 1;
    }

    memset(&data_rw, 0, sizeof(data_rw));
    memset(&data_rod, 0, sizeof(data_rod));
    memset(&cong_rw, 0, sizeof(cong_rw));
    memset(&cong_rod, 0, sizeof(cong_rod));
    memset(&sb_rw, 0, sizeof(sb_rw));
    memset(&sb_rod, 0, sizeof(sb_rod));
    memset(&rec_rw, 0, sizeof(rec_rw));
    memset(&rec_rod, 0, sizeof(rec_rod));
    memset(&obs_rw, 0, sizeof(obs_rw));
    memset(&obs_rod, 0, sizeof(obs_rod));

    if (has_path || !estats_admin_denied) {
	if (GetPerTcp6ConnectionEStats(row, TcpConnectionEstatsData,
		(PUCHAR)&data_rw, 0, sizeof(data_rw), NULL, 0, 0,
		(PUCHAR)&data_rod, 0, sizeof(data_rod)) == NO_ERROR) {
	    if (!data_rw.EnableCollection && !estats_admin_denied) {
		ensure_tcp6_estats_enabled(row, TcpConnectionEstatsData);
		GetPerTcp6ConnectionEStats(row, TcpConnectionEstatsData,
		    (PUCHAR)&data_rw, 0, sizeof(data_rw), NULL, 0, 0,
		    (PUCHAR)&data_rod, 0, sizeof(data_rod));
	    }
	    if (data_rw.EnableCollection)
		has_data = 1;
	}

	if (GetPerTcp6ConnectionEStats(row, TcpConnectionEstatsSndCong,
		(PUCHAR)&cong_rw, 0, sizeof(cong_rw), NULL, 0, 0,
		(PUCHAR)&cong_rod, 0, sizeof(cong_rod)) == NO_ERROR) {
	    if (!cong_rw.EnableCollection && !estats_admin_denied) {
		ensure_tcp6_estats_enabled(row, TcpConnectionEstatsSndCong);
		GetPerTcp6ConnectionEStats(row, TcpConnectionEstatsSndCong,
		    (PUCHAR)&cong_rw, 0, sizeof(cong_rw), NULL, 0, 0,
		    (PUCHAR)&cong_rod, 0, sizeof(cong_rod));
	    }
	    if (cong_rw.EnableCollection)
		has_cong = 1;
	}

	if (GetPerTcp6ConnectionEStats(row, TcpConnectionEstatsSendBuff,
		(PUCHAR)&sb_rw, 0, sizeof(sb_rw), NULL, 0, 0,
		(PUCHAR)&sb_rod, 0, sizeof(sb_rod)) == NO_ERROR) {
	    if (!sb_rw.EnableCollection && !estats_admin_denied) {
		ensure_tcp6_estats_enabled(row, TcpConnectionEstatsSendBuff);
		GetPerTcp6ConnectionEStats(row, TcpConnectionEstatsSendBuff,
		    (PUCHAR)&sb_rw, 0, sizeof(sb_rw), NULL, 0, 0,
		    (PUCHAR)&sb_rod, 0, sizeof(sb_rod));
	    }
	    if (sb_rw.EnableCollection)
		has_sb = 1;
	}

	if (GetPerTcp6ConnectionEStats(row, TcpConnectionEstatsRec,
		(PUCHAR)&rec_rw, 0, sizeof(rec_rw), NULL, 0, 0,
		(PUCHAR)&rec_rod, 0, sizeof(rec_rod)) == NO_ERROR) {
	    if (!rec_rw.EnableCollection && !estats_admin_denied) {
		ensure_tcp6_estats_enabled(row, TcpConnectionEstatsRec);
		GetPerTcp6ConnectionEStats(row, TcpConnectionEstatsRec,
		    (PUCHAR)&rec_rw, 0, sizeof(rec_rw), NULL, 0, 0,
		    (PUCHAR)&rec_rod, 0, sizeof(rec_rod));
	    }
	    if (rec_rw.EnableCollection)
		has_rec = 1;
	}

	if (GetPerTcp6ConnectionEStats(row, TcpConnectionEstatsObsRec,
		(PUCHAR)&obs_rw, 0, sizeof(obs_rw), NULL, 0, 0,
		(PUCHAR)&obs_rod, 0, sizeof(obs_rod)) == NO_ERROR) {
	    if (!obs_rw.EnableCollection && !estats_admin_denied) {
		ensure_tcp6_estats_enabled(row, TcpConnectionEstatsObsRec);
		GetPerTcp6ConnectionEStats(row, TcpConnectionEstatsObsRec,
		    (PUCHAR)&obs_rw, 0, sizeof(obs_rw), NULL, 0, 0,
		    (PUCHAR)&obs_rod, 0, sizeof(obs_rod));
	    }
	    if (obs_rw.EnableCollection)
		has_obs = 1;
	}
    }

    memset(&frtt_rw, 0, sizeof(frtt_rw));
    memset(&frtt_rod, 0, sizeof(frtt_rod));
    if (GetPerTcp6ConnectionEStats(row, TcpConnectionEstatsFineRtt,
	    (PUCHAR)&frtt_rw, 0, sizeof(frtt_rw), NULL, 0, 0,
	    (PUCHAR)&frtt_rod, 0, sizeof(frtt_rod)) == NO_ERROR) {
	if (!frtt_rw.EnableCollection && !estats_admin_denied) {
	    ensure_tcp6_estats_enabled(row, TcpConnectionEstatsFineRtt);
	    GetPerTcp6ConnectionEStats(row, TcpConnectionEstatsFineRtt,
		(PUCHAR)&frtt_rw, 0, sizeof(frtt_rw), NULL, 0, 0,
		(PUCHAR)&frtt_rod, 0, sizeof(frtt_rod));
	}
	if (frtt_rw.EnableCollection)
	    has_frtt = 1;
    }

    memset(&bw_rw, 0, sizeof(bw_rw));
    memset(&bw_rod, 0, sizeof(bw_rod));
    if (GetPerTcp6ConnectionEStats(row, TcpConnectionEstatsBandwidth,
	    (PUCHAR)&bw_rw, 0, sizeof(bw_rw), NULL, 0, 0,
	    (PUCHAR)&bw_rod, 0, sizeof(bw_rod)) == NO_ERROR) {
	if (bw_rw.EnableCollectionOutbound != TcpBoolOptEnabled && !estats_admin_denied) {
	    ensure_tcp6_estats_enabled(row, TcpConnectionEstatsBandwidth);
	    GetPerTcp6ConnectionEStats(row, TcpConnectionEstatsBandwidth,
		(PUCHAR)&bw_rw, 0, sizeof(bw_rw), NULL, 0, 0,
		(PUCHAR)&bw_rod, 0, sizeof(bw_rod));
	}
	if (bw_rw.EnableCollectionOutbound == TcpBoolOptEnabled ||
	    bw_rw.EnableCollectionInbound == TcpBoolOptEnabled)
	    has_bw = 1;
    }

    populate_estats_common(ss,
	has_syn, &syn_ros,
	has_path, &path_rod,
	has_data, &data_rod,
	has_cong, &cong_rod,
	has_sb, &sb_rod,
	has_rec, &rec_rod,
	has_obs, &obs_rod,
	has_frtt, &frtt_rod,
	has_bw, &bw_rod);
}

static void *
alloc_tcp_table(ULONG af, TCP_TABLE_CLASS cls)
{
    DWORD dwSize = 0;
    DWORD ret;
    void *buf = NULL;
    int attempt;

    for (attempt = 0; attempt < 5; attempt++) {
	ret = GetExtendedTcpTable(NULL, &dwSize, TRUE, af, cls, 0);
	if (ret != ERROR_INSUFFICIENT_BUFFER || dwSize == 0)
	    return NULL;
	dwSize += (dwSize / 5) + 256;
	buf = malloc(dwSize);
	if (buf == NULL)
	    return NULL;
	ret = GetExtendedTcpTable(buf, &dwSize, TRUE, af, cls, 0);
	if (ret == NO_ERROR)
	    return buf;
	free(buf);
	buf = NULL;
	if (ret != ERROR_INSUFFICIENT_BUFFER)
	    break;
    }
    return NULL;
}

static void *
alloc_udp_table(ULONG af, UDP_TABLE_CLASS cls)
{
    DWORD dwSize = 0;
    DWORD ret;
    void *buf = NULL;
    int attempt;

    for (attempt = 0; attempt < 5; attempt++) {
	ret = GetExtendedUdpTable(NULL, &dwSize, TRUE, af, cls, 0);
	if (ret != ERROR_INSUFFICIENT_BUFFER || dwSize == 0)
	    return NULL;
	dwSize += (dwSize / 5) + 256;
	buf = malloc(dwSize);
	if (buf == NULL)
	    return NULL;
	ret = GetExtendedUdpTable(buf, &dwSize, TRUE, af, cls, 0);
	if (ret == NO_ERROR)
	    return buf;
	free(buf);
	buf = NULL;
	if (ret != ERROR_INSUFFICIENT_BUFFER)
	    break;
    }
    return NULL;
}

static int
is_ipv6_zero(const UCHAR addr[16])
{
    int i;
    for (i = 0; i < 16; i++) {
	if (addr[i] != 0)
	    return 0;
    }
    return 1;
}

static int
refresh_tcp4(int indom)
{
    PMIB_TCPTABLE_OWNER_MODULE pModTable;
    DWORD i;
    int sts = 0;

    pModTable = (PMIB_TCPTABLE_OWNER_MODULE)alloc_tcp_table(AF_INET, TCP_TABLE_OWNER_MODULE_ALL);
    if (pModTable == NULL)
	return 0;

    for (i = 0; i < pModTable->dwNumEntries; i++) {
	MIB_TCPROW_OWNER_MODULE *row = &pModTable->table[i];
	ss_stats_t parsed_ss;
	char src_ip[INET_ADDRSTRLEN] = {0};
	char dst_ip[INET_ADDRSTRLEN] = {0};
	struct in_addr src_addr, dst_addr;
	unsigned int sport, dport;

	memset(&parsed_ss, 0, sizeof(parsed_ss));
	pmstrncpy(parsed_ss.netid, sizeof(parsed_ss.netid), "tcp");
	pmstrncpy(parsed_ss.state, sizeof(parsed_ss.state), tcp_state_to_str(row->dwState));
	parsed_ss.v6only = 0;

	src_addr.s_addr = row->dwLocalAddr;
	dst_addr.s_addr = row->dwRemoteAddr;
	inet_ntop(AF_INET, &src_addr, src_ip, sizeof(src_ip));
	inet_ntop(AF_INET, &dst_addr, dst_ip, sizeof(dst_ip));

	sport = (unsigned int)ntohs((u_short)row->dwLocalPort);
	dport = (unsigned int)ntohs((u_short)row->dwRemotePort);

	pmsprintf(parsed_ss.src, sizeof(parsed_ss.src), "%s:%u", src_ip, sport);
	if (row->dwState == MIB_TCP_STATE_LISTEN || (row->dwRemoteAddr == 0 && dport == 0))
	    pmsprintf(parsed_ss.dst, sizeof(parsed_ss.dst), "%s:*", dst_ip);
	else
	    pmsprintf(parsed_ss.dst, sizeof(parsed_ss.dst), "%s:%u", dst_ip, dport);

	if (!ss_match_filter(&parsed_ss, sport, dport))
	    continue;

	parsed_ss.pid = (__uint32_t)row->dwOwningPid;
	parsed_ss.uid = pid_to_uid_and_cgroup(row->dwOwningPid, parsed_ss.cgroup, sizeof(parsed_ss.cgroup));
	parsed_ss.sk = hash_socket_identity(&parsed_ss);
	parsed_ss.inode = (row->liCreateTimestamp.QuadPart != 0)
			  ? (__int64_t)row->liCreateTimestamp.QuadPart
			  : (__int64_t)(parsed_ss.sk & 0x7FFFFFFFFFFFFFFFULL);
	parsed_ss.skmem_rcv_buf = 65536;
	parsed_ss.skmem_snd_buf = 65536;
	parsed_ss.skmem_ropt_mem = (row->OwningModuleInfo[0] != 0) ? 128 : 0;
	pmsprintf(parsed_ss.skmem_str, sizeof(parsed_ss.skmem_str),
		  "r0,rb65536,t0,tb65536,f0,w0,o%u,bl0,d0", parsed_ss.skmem_ropt_mem);
	pmstrncpy(parsed_ss.retrans_str, sizeof(parsed_ss.retrans_str), "0/0");

	if (row->dwState == MIB_TCP_STATE_TIME_WAIT) {
	    pmstrncpy(parsed_ss.timer_name, sizeof(parsed_ss.timer_name), "timewait");
	    pmstrncpy(parsed_ss.timer_expire_str, sizeof(parsed_ss.timer_expire_str), "60sec");
	    pmsprintf(parsed_ss.timer_str, sizeof(parsed_ss.timer_str), "timewait,60sec,0");
	} else if (row->dwState >= MIB_TCP_STATE_SYN_SENT &&
		   row->dwState <= MIB_TCP_STATE_LAST_ACK) {
	    MIB_TCPROW base_row;
	    base_row.dwState = row->dwState;
	    base_row.dwLocalAddr = row->dwLocalAddr;
	    base_row.dwLocalPort = row->dwLocalPort;
	    base_row.dwRemoteAddr = row->dwRemoteAddr;
	    base_row.dwRemotePort = row->dwRemotePort;
	    collect_tcp4_estats(&base_row, &parsed_ss);
	}

	if ((sts = ss_store_entry(indom, &parsed_ss)) < 0) {
	    free(pModTable);
	    return sts;
	}
    }

    free(pModTable);
    return 0;
}

static int
refresh_tcp6(int indom)
{
    PMIB_TCP6TABLE_OWNER_MODULE pModTable;
    DWORD i;
    int sts = 0;

    pModTable = (PMIB_TCP6TABLE_OWNER_MODULE)alloc_tcp_table(AF_INET6, TCP_TABLE_OWNER_MODULE_ALL);
    if (pModTable == NULL)
	return 0;

    for (i = 0; i < pModTable->dwNumEntries; i++) {
	MIB_TCP6ROW_OWNER_MODULE *row = &pModTable->table[i];
	ss_stats_t parsed_ss;
	char src_ip[INET6_ADDRSTRLEN] = {0};
	char dst_ip[INET6_ADDRSTRLEN] = {0};
	unsigned int sport, dport;

	memset(&parsed_ss, 0, sizeof(parsed_ss));
	pmstrncpy(parsed_ss.netid, sizeof(parsed_ss.netid), "tcp");
	pmstrncpy(parsed_ss.state, sizeof(parsed_ss.state), tcp_state_to_str(row->dwState));
	parsed_ss.v6only = IN6_IS_ADDR_V4MAPPED((const IN6_ADDR *)row->ucLocalAddr) ? 0 : 1;

	inet_ntop(AF_INET6, row->ucLocalAddr, src_ip, sizeof(src_ip));
	inet_ntop(AF_INET6, row->ucRemoteAddr, dst_ip, sizeof(dst_ip));

	sport = (unsigned int)ntohs((u_short)row->dwLocalPort);
	dport = (unsigned int)ntohs((u_short)row->dwRemotePort);

	pmsprintf(parsed_ss.src, sizeof(parsed_ss.src), "[%s]:%u", src_ip, sport);
	if (row->dwState == MIB_TCP_STATE_LISTEN || (is_ipv6_zero(row->ucRemoteAddr) && dport == 0))
	    pmsprintf(parsed_ss.dst, sizeof(parsed_ss.dst), "[%s]:*", dst_ip);
	else
	    pmsprintf(parsed_ss.dst, sizeof(parsed_ss.dst), "[%s]:%u", dst_ip, dport);

	if (!ss_match_filter(&parsed_ss, sport, dport))
	    continue;

	parsed_ss.pid = (__uint32_t)row->dwOwningPid;
	parsed_ss.uid = pid_to_uid_and_cgroup(row->dwOwningPid, parsed_ss.cgroup, sizeof(parsed_ss.cgroup));
	parsed_ss.sk = hash_socket_identity(&parsed_ss);
	parsed_ss.inode = (row->liCreateTimestamp.QuadPart != 0)
			  ? (__int64_t)row->liCreateTimestamp.QuadPart
			  : (__int64_t)(parsed_ss.sk & 0x7FFFFFFFFFFFFFFFULL);
	parsed_ss.skmem_rcv_buf = 65536;
	parsed_ss.skmem_snd_buf = 65536;
	parsed_ss.skmem_ropt_mem = (row->OwningModuleInfo[0] != 0) ? 128 : 0;
	pmsprintf(parsed_ss.skmem_str, sizeof(parsed_ss.skmem_str),
		  "r0,rb65536,t0,tb65536,f0,w0,o%u,bl0,d0", parsed_ss.skmem_ropt_mem);
	pmstrncpy(parsed_ss.retrans_str, sizeof(parsed_ss.retrans_str), "0/0");

	if (row->dwState == MIB_TCP_STATE_TIME_WAIT) {
	    pmstrncpy(parsed_ss.timer_name, sizeof(parsed_ss.timer_name), "timewait");
	    pmstrncpy(parsed_ss.timer_expire_str, sizeof(parsed_ss.timer_expire_str), "60sec");
	    pmsprintf(parsed_ss.timer_str, sizeof(parsed_ss.timer_str), "timewait,60sec,0");
	} else if (row->dwState >= MIB_TCP_STATE_SYN_SENT &&
		   row->dwState <= MIB_TCP_STATE_LAST_ACK) {
	    MIB_TCP6ROW base_row6;
	    memset(&base_row6, 0, sizeof(base_row6));
	    base_row6.State = (MIB_TCP_STATE)row->dwState;
	    memcpy(&base_row6.LocalAddr, row->ucLocalAddr, 16);
	    base_row6.dwLocalScopeId = row->dwLocalScopeId;
	    base_row6.dwLocalPort = row->dwLocalPort;
	    memcpy(&base_row6.RemoteAddr, row->ucRemoteAddr, 16);
	    base_row6.dwRemoteScopeId = row->dwRemoteScopeId;
	    base_row6.dwRemotePort = row->dwRemotePort;
	    collect_tcp6_estats(&base_row6, &parsed_ss);
	}

	if ((sts = ss_store_entry(indom, &parsed_ss)) < 0) {
	    free(pModTable);
	    return sts;
	}
    }

    free(pModTable);
    return 0;
}

static int
refresh_udp4(int indom)
{
    PMIB_UDPTABLE_OWNER_MODULE pModTable;
    DWORD i;
    int sts = 0;

    pModTable = (PMIB_UDPTABLE_OWNER_MODULE)alloc_udp_table(AF_INET, UDP_TABLE_OWNER_MODULE);
    if (pModTable == NULL)
	return 0;

    for (i = 0; i < pModTable->dwNumEntries; i++) {
	MIB_UDPROW_OWNER_MODULE *row = &pModTable->table[i];
	ss_stats_t parsed_ss;
	char src_ip[INET_ADDRSTRLEN] = {0};
	struct in_addr src_addr;
	unsigned int sport;

	memset(&parsed_ss, 0, sizeof(parsed_ss));
	pmstrncpy(parsed_ss.netid, sizeof(parsed_ss.netid), "udp");
	pmstrncpy(parsed_ss.state, sizeof(parsed_ss.state), "UNCONN");
	parsed_ss.v6only = 0;

	src_addr.s_addr = row->dwLocalAddr;
	inet_ntop(AF_INET, &src_addr, src_ip, sizeof(src_ip));
	sport = (unsigned int)ntohs((u_short)row->dwLocalPort);

	pmsprintf(parsed_ss.src, sizeof(parsed_ss.src), "%s:%u", src_ip, sport);
	pmstrncpy(parsed_ss.dst, sizeof(parsed_ss.dst), "0.0.0.0:*");

	if (!ss_match_filter(&parsed_ss, sport, 0))
	    continue;

	parsed_ss.pid = (__uint32_t)row->dwOwningPid;
	parsed_ss.uid = pid_to_uid_and_cgroup(row->dwOwningPid, parsed_ss.cgroup, sizeof(parsed_ss.cgroup));
	parsed_ss.sk = hash_socket_identity(&parsed_ss);
	parsed_ss.inode = (row->liCreateTimestamp.QuadPart != 0)
			  ? (__int64_t)row->liCreateTimestamp.QuadPart
			  : (__int64_t)(parsed_ss.sk & 0x7FFFFFFFFFFFFFFFULL);
	parsed_ss.skmem_rcv_buf = 65536;
	parsed_ss.skmem_snd_buf = 65536;
	parsed_ss.skmem_ropt_mem = 0;
	pmsprintf(parsed_ss.skmem_str, sizeof(parsed_ss.skmem_str),
		  "r0,rb65536,t0,tb65536,f0,w0,o0,bl0,d0");
	pmstrncpy(parsed_ss.retrans_str, sizeof(parsed_ss.retrans_str), "0/0");

	if ((sts = ss_store_entry(indom, &parsed_ss)) < 0) {
	    free(pModTable);
	    return sts;
	}
    }

    free(pModTable);
    return 0;
}

static int
refresh_udp6(int indom)
{
    PMIB_UDP6TABLE_OWNER_MODULE pModTable;
    DWORD i;
    int sts = 0;

    pModTable = (PMIB_UDP6TABLE_OWNER_MODULE)alloc_udp_table(AF_INET6, UDP_TABLE_OWNER_MODULE);
    if (pModTable == NULL)
	return 0;

    for (i = 0; i < pModTable->dwNumEntries; i++) {
	MIB_UDP6ROW_OWNER_MODULE *row = &pModTable->table[i];
	ss_stats_t parsed_ss;
	char src_ip[INET6_ADDRSTRLEN] = {0};
	unsigned int sport;

	memset(&parsed_ss, 0, sizeof(parsed_ss));
	pmstrncpy(parsed_ss.netid, sizeof(parsed_ss.netid), "udp");
	pmstrncpy(parsed_ss.state, sizeof(parsed_ss.state), "UNCONN");
	parsed_ss.v6only = IN6_IS_ADDR_V4MAPPED((const IN6_ADDR *)row->ucLocalAddr) ? 0 : 1;

	inet_ntop(AF_INET6, row->ucLocalAddr, src_ip, sizeof(src_ip));
	sport = (unsigned int)ntohs((u_short)row->dwLocalPort);

	pmsprintf(parsed_ss.src, sizeof(parsed_ss.src), "[%s]:%u", src_ip, sport);
	pmstrncpy(parsed_ss.dst, sizeof(parsed_ss.dst), "[::]:*");

	if (!ss_match_filter(&parsed_ss, sport, 0))
	    continue;

	parsed_ss.pid = (__uint32_t)row->dwOwningPid;
	parsed_ss.uid = pid_to_uid_and_cgroup(row->dwOwningPid, parsed_ss.cgroup, sizeof(parsed_ss.cgroup));
	parsed_ss.sk = hash_socket_identity(&parsed_ss);
	parsed_ss.inode = (row->liCreateTimestamp.QuadPart != 0)
			  ? (__int64_t)row->liCreateTimestamp.QuadPart
			  : (__int64_t)(parsed_ss.sk & 0x7FFFFFFFFFFFFFFFULL);
	parsed_ss.skmem_rcv_buf = 65536;
	parsed_ss.skmem_snd_buf = 65536;
	parsed_ss.skmem_ropt_mem = 0;
	pmsprintf(parsed_ss.skmem_str, sizeof(parsed_ss.skmem_str),
		  "r0,rb65536,t0,tb65536,f0,w0,o0,bl0,d0");
	pmstrncpy(parsed_ss.retrans_str, sizeof(parsed_ss.retrans_str), "0/0");

	if ((sts = ss_store_entry(indom, &parsed_ss)) < 0) {
	    free(pModTable);
	    return sts;
	}
    }

    free(pModTable);
    return 0;
}

#endif /* _WIN32 */

int
ss_refresh(int indom)
{
    const char *qa_path;
    int sts = 0;

    if (ss_filter == NULL) {
	if ((ss_filter = strdup("state all")) == NULL)
	    return -ENOMEM;
    }

    if ((qa_path = getenv("PCPQA_PMDA_SOCKETS")) != NULL && qa_path[0] != '\0')
	return ss_refresh_from_file(indom, qa_path);

#ifdef _WIN32
    reset_uid_cache();
    pmdaCacheOp(indom, PMDA_CACHE_INACTIVE);

    if ((sts = refresh_udp4(indom)) < 0)
	return sts;
    if ((sts = refresh_udp6(indom)) < 0)
	return sts;
    if ((sts = refresh_tcp4(indom)) < 0)
	return sts;
    if ((sts = refresh_tcp6(indom)) < 0)
	return sts;

    /* purge inactive/closed sockets after 10min, and free private data */
    pmdaCachePurgeCallback(indom, 600, ss_free);
    pmdaCacheOp(indom, PMDA_CACHE_SYNC);
#endif

    return sts;
}

/*
 * Pure-C decoupled XNU TCP PCB parser for Darwin Sockets PMDA (Domain 154).
 *
 * - On macOS (__APPLE__), parse_pcblist64() parses the public MacOSX.sdk
 *   `net.inet.tcp.pcblist64` (`struct xinpgen` + `struct xtcpcb64`) stream
 *   strictly via `xig_len` headers with overflow-safe bounds checks.
 * - Unconditionally on macOS, Linux, and Windows, parse_pcblist_n() parses
 *   variable-length `XSO_*` record streams strictly via `(xso_len, xso_kind)`
 *   headers in any sub-record order, reserving 256 LISTEN sockets and sorting
 *   up to 512 active sockets worst-first (backoff -> rtt -> sendq -> recvq).
 *
 * Copyright (c) 2026 Red Hat.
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
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef __APPLE__
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netinet/in_pcb.h>
#include <netinet/tcp_fsm.h>
#include <netinet/tcp_var.h>
#endif

#include "darwin_pcb.h"

const char *
darwin_tcp_state_name(int t_state)
{
    switch (t_state) {
    case DARWIN_TCPS_CLOSED:       return "CLOSE";
    case DARWIN_TCPS_LISTEN:       return "LISTEN";
    case DARWIN_TCPS_SYN_SENT:     return "SYN-SENT";
    case DARWIN_TCPS_SYN_RECEIVED: return "SYN-RECV";
    case DARWIN_TCPS_ESTABLISHED:  return "ESTAB";
    case DARWIN_TCPS_CLOSE_WAIT:   return "CLOSE-WAIT";
    case DARWIN_TCPS_FIN_WAIT_1:   return "FIN-WAIT-1";
    case DARWIN_TCPS_CLOSING:      return "CLOSING";
    case DARWIN_TCPS_LAST_ACK:     return "LAST-ACK";
    case DARWIN_TCPS_FIN_WAIT_2:   return "FIN-WAIT-2";
    case DARWIN_TCPS_TIME_WAIT:    return "TIME-WAIT";
    default:                       return "UNKNOWN";
    }
}

void
socket_table_init(socket_table_t *tbl, uint32_t max_active, uint32_t max_listen)
{
    if (!tbl)
        return;
    memset(tbl, 0, sizeof(*tbl));
    tbl->max_active = max_active > 0 ? max_active : DARWIN_SOCK_MAX_ACTIVE;
    tbl->max_listen = max_listen > 0 ? max_listen : DARWIN_SOCK_MAX_LISTEN;
}

void
socket_table_free(socket_table_t *tbl)
{
    if (!tbl)
        return;
    free(tbl->entries);
    tbl->entries = NULL;
    tbl->count = 0;
    tbl->capacity = 0;
    tbl->total = 0;
    tbl->truncated = 0;
}

static uint16_t
read_be16(uint16_t net_val)
{
    const uint8_t *b = (const uint8_t *)&net_val;
    return (uint16_t)(((uint16_t)b[0] << 8) | (uint16_t)b[1]);
}

static void
format_ipv4(const uint8_t addr[4], uint16_t port_be, char *dst, size_t dstlen)
{
    unsigned int port = (unsigned int)read_be16(port_be);
    snprintf(dst, dstlen, "%u.%u.%u.%u:%u",
             (unsigned int)addr[0], (unsigned int)addr[1],
             (unsigned int)addr[2], (unsigned int)addr[3], port);
}

static void
format_ipv6(const uint8_t addr[16], uint16_t port_be, char *dst, size_t dstlen)
{
    unsigned int port = (unsigned int)read_be16(port_be);
#ifdef __APPLE__
    char ipbuf[INET6_ADDRSTRLEN];
    if (inet_ntop(AF_INET6, addr, ipbuf, sizeof(ipbuf)) != NULL) {
        snprintf(dst, dstlen, "[%s]:%u", ipbuf, port);
        return;
    }
#endif
    int all_zero = 1;
    int is_loopback = 1;
    for (int i = 0; i < 16; i++) {
        if (addr[i] != 0)
            all_zero = 0;
        if ((i < 15 && addr[i] != 0) || (i == 15 && addr[i] != 1))
            is_loopback = 0;
    }
    if (all_zero) {
        snprintf(dst, dstlen, "[::]:%u", port);
    } else if (is_loopback) {
        snprintf(dst, dstlen, "[::1]:%u", port);
    } else {
        uint16_t g[8];
        for (int i = 0; i < 8; i++)
            g[i] = (uint16_t)(((uint16_t)addr[2 * i] << 8) | (uint16_t)addr[2 * i + 1]);
        snprintf(dst, dstlen, "[%x:%x:%x:%x:%x:%x:%x:%x]:%u",
                 g[0], g[1], g[2], g[3], g[4], g[5], g[6], g[7], port);
    }
}

static int
contains_ci(const char *haystack, const char *needle)
{
    size_t nlen;

    if (!haystack || !needle)
        return 0;
    nlen = strlen(needle);
    if (nlen == 0)
        return 1;
    for (const char *p = haystack; *p != '\0'; p++) {
        size_t i = 0;
        while (i < nlen && p[i] != '\0' &&
               tolower((unsigned char)p[i]) == tolower((unsigned char)needle[i]))
            i++;
        if (i == nlen)
            return 1;
    }
    return 0;
}

static int
filter_matches(const char *filter, const darwin_socket_stats_t *st)
{
    if (!filter || filter[0] == '\0')
        return 1;
    if (contains_ci(filter, "state all"))
        return 1;
    if (contains_ci(filter, "state listening") || contains_ci(filter, "state listen"))
        return st->is_listen;
    if (contains_ci(filter, "state established") || contains_ci(filter, "state estab"))
        return strcmp(st->state, "ESTAB") == 0;
    if (contains_ci(filter, "state close-wait"))
        return strcmp(st->state, "CLOSE-WAIT") == 0;
    if (contains_ci(filter, "state time-wait"))
        return strcmp(st->state, "TIME-WAIT") == 0;
    if (contains_ci(filter, "state connected"))
        return !st->is_listen && strcmp(st->state, "CLOSE") != 0;
    return 1;
}

/* Worst-first comparator for active (non-LISTEN) sockets: backoff -> rtt -> sendq -> recvq */
static int
compare_active_worst_first(const void *pa, const void *pb)
{
    const darwin_socket_stats_t *a = (const darwin_socket_stats_t *)pa;
    const darwin_socket_stats_t *b = (const darwin_socket_stats_t *)pb;

    if (a->backoff != b->backoff)
        return (b->backoff > a->backoff) ? 1 : -1;
    if (a->rtt != b->rtt)
        return (b->rtt > a->rtt) ? 1 : -1;
    if (a->sendq != b->sendq)
        return (b->sendq > a->sendq) ? 1 : -1;
    if (a->recvq != b->recvq)
        return (b->recvq > a->recvq) ? 1 : -1;
    if (a->so_pcb != b->so_pcb)
        return (a->so_pcb < b->so_pcb) ? -1 : 1;
    return strcmp(a->instname, b->instname);
}

static int
push_vec(darwin_socket_stats_t **arr, size_t *count, size_t *cap, const darwin_socket_stats_t *item)
{
    if (*count >= *cap) {
        size_t new_cap;
        if (*cap == 0) {
            new_cap = 64;
        } else {
            if (*cap > SIZE_MAX / (2 * sizeof(darwin_socket_stats_t)))
                return -1;
            new_cap = *cap * 2;
        }
        darwin_socket_stats_t *grown = (darwin_socket_stats_t *)realloc(
            *arr, new_cap * sizeof(darwin_socket_stats_t));
        if (!grown)
            return -1;
        *arr = grown;
        *cap = new_cap;
    }
    (*arr)[(*count)++] = *item;
    return 0;
}

/* Format canonical instance name `<netid>/<src><-><dst>` (matching linux/windows_sockets) */
static void
format_instname(darwin_socket_stats_t *rec)
{
    const char *nid = rec->netid[0] ? rec->netid : "tcp";
    if (rec->so_pcb != 0) {
        snprintf(rec->instname, sizeof(rec->instname), "%s/%s<->%s#%llx",
                 nid, rec->src, rec->dst, (unsigned long long)rec->so_pcb);
    } else {
        snprintf(rec->instname, sizeof(rec->instname), "%s/%s<->%s",
                 nid, rec->src, rec->dst);
    }
}

static int
commit_record(darwin_socket_stats_t *rec,
              int has_socket,
              int has_inpcb,
              int has_tcpcb,
              const char *filter,
              darwin_socket_stats_t **listen_vec, size_t *listen_n, size_t *listen_cap,
              darwin_socket_stats_t **active_vec, size_t *active_n, size_t *active_cap,
              uint32_t *total_matched)
{
    if (!has_socket || !has_inpcb || !has_tcpcb)
        return 0;
    if (!filter_matches(filter, rec))
        return 0;

    format_instname(rec);
    (*total_matched)++;
    if (rec->is_listen)
        return push_vec(listen_vec, listen_n, listen_cap, rec);
    return push_vec(active_vec, active_n, active_cap, rec);
}

static int
finalize_table(socket_table_t *out,
               darwin_socket_stats_t *listen_vec, size_t listen_n,
               darwin_socket_stats_t *active_vec, size_t active_n,
               uint32_t total_matched)
{
    uint32_t max_active = out->max_active ? out->max_active : DARWIN_SOCK_MAX_ACTIVE;
    uint32_t max_listen = out->max_listen ? out->max_listen : DARWIN_SOCK_MAX_LISTEN;
    size_t keep_listen = (listen_n < max_listen) ? listen_n : max_listen;
    size_t keep_active = (active_n < max_active) ? active_n : max_active;
    size_t keep_total = keep_listen + keep_active;

    if (active_n > 1)
        qsort(active_vec, active_n, sizeof(darwin_socket_stats_t), compare_active_worst_first);

    if (keep_total > out->capacity) {
        if (keep_total > SIZE_MAX / sizeof(darwin_socket_stats_t))
            return -1;
        darwin_socket_stats_t *grown = (darwin_socket_stats_t *)realloc(
            out->entries, keep_total * sizeof(darwin_socket_stats_t));
        if (!grown)
            return -1;
        out->entries = grown;
        out->capacity = keep_total;
    }

    if (keep_listen > 0)
        memcpy(out->entries, listen_vec, keep_listen * sizeof(darwin_socket_stats_t));
    if (keep_active > 0)
        memcpy(out->entries + keep_listen, active_vec, keep_active * sizeof(darwin_socket_stats_t));

    /* Only mutate out->count/total/truncated after all allocations succeed */
    out->max_active = max_active;
    out->max_listen = max_listen;
    out->count = keep_total;
    out->total = total_matched;
    out->truncated = (total_matched > (uint32_t)keep_total)
                     ? (total_matched - (uint32_t)keep_total)
                     : 0u;
    return 0;
}

int
parse_pcblist_n(const void *buf, size_t len, const char *filter, socket_table_t *out)
{
    const uint8_t *base = (const uint8_t *)buf;
    const size_t xig_min = sizeof(darwin_xinpgen_t);
    size_t offset = 0;
    uint32_t hdr_len = 0;

    darwin_socket_stats_t *listen_vec = NULL;
    size_t listen_n = 0, listen_cap = 0;
    darwin_socket_stats_t *active_vec = NULL;
    size_t active_n = 0, active_cap = 0;
    uint32_t total_matched = 0;

    darwin_socket_stats_t cur;
    uint32_t seen_mask = 0;

    if (!out)
        return -1;

    if (!buf || len < xig_min) {
        out->count = 0;
        out->total = 0;
        out->truncated = 0;
        return 0;
    }

    /* Leading struct xinpgen header */
    memcpy(&hdr_len, base, sizeof(hdr_len));
    if (hdr_len < xig_min || hdr_len > len) {
        out->count = 0;
        out->total = 0;
        out->truncated = 0;
        return 0;
    }
    offset = hdr_len;
    memset(&cur, 0, sizeof(cur));

    /*
     * Walk variable-length XSO_* sub-records strictly via (xso_len, xso_kind).
     * Trailing xinpgen sentinel has chunk_len <= xig_min (never mis-parsed as
     * XSO_* even when xig_count is 1, 2, 4, 8, 16, or 32!).
     * Sub-records may arrive in any order; seeing a repeated kind flushes cur.
     */
    while (len - offset >= 8) {
        uint32_t chunk_len = 0;
        uint32_t chunk_kind = 0;

        memcpy(&chunk_len, base + offset, sizeof(chunk_len));
        memcpy(&chunk_kind, base + offset + 4, sizeof(chunk_kind));

        if (chunk_len < 8 || chunk_len > len - offset)
            break;

        /* Trailing struct xinpgen sentinel (sizeof(xinpgen) == 24 < all XSO_* structs) */
        if (chunk_len <= xig_min)
            break;

        if (chunk_kind == DARWIN_XSO_SOCKET ||
            chunk_kind == DARWIN_XSO_RCVBUF ||
            chunk_kind == DARWIN_XSO_SNDBUF ||
            chunk_kind == DARWIN_XSO_INPCB ||
            chunk_kind == DARWIN_XSO_TCPCB) {
            if ((seen_mask & chunk_kind) != 0) {
                if (commit_record(&cur,
                                  (seen_mask & DARWIN_XSO_SOCKET) != 0,
                                  (seen_mask & DARWIN_XSO_INPCB) != 0,
                                  (seen_mask & DARWIN_XSO_TCPCB) != 0,
                                  filter,
                                  &listen_vec, &listen_n, &listen_cap,
                                  &active_vec, &active_n, &active_cap,
                                  &total_matched) < 0)
                    goto oom;
                memset(&cur, 0, sizeof(cur));
                seen_mask = 0;
            }
        }

        if (chunk_kind == DARWIN_XSO_SOCKET) {
            if (chunk_len >= sizeof(darwin_xsocket_n_t)) {
                darwin_xsocket_n_t xs;
                memcpy(&xs, base + offset, sizeof(xs));
                cur.so_pcb = xs.so_pcb;
                cur.uid = xs.so_uid;
                cur.pid = (xs.so_last_pid > 0) ? (uint32_t)xs.so_last_pid : 0u;
                seen_mask |= DARWIN_XSO_SOCKET;
            }
        } else if (chunk_kind == DARWIN_XSO_RCVBUF) {
            if (chunk_len >= sizeof(darwin_xsockbuf_n_t)) {
                darwin_xsockbuf_n_t sb;
                memcpy(&sb, base + offset, sizeof(sb));
                cur.recvq = (sb.sb_cc > 0x7fffffffu) ? 0x7fffffff : (int32_t)sb.sb_cc;
                seen_mask |= DARWIN_XSO_RCVBUF;
            }
        } else if (chunk_kind == DARWIN_XSO_SNDBUF) {
            if (chunk_len >= sizeof(darwin_xsockbuf_n_t)) {
                darwin_xsockbuf_n_t sb;
                memcpy(&sb, base + offset, sizeof(sb));
                cur.sendq = (sb.sb_cc > 0x7fffffffu) ? 0x7fffffff : (int32_t)sb.sb_cc;
                seen_mask |= DARWIN_XSO_SNDBUF;
            }
        } else if (chunk_kind == DARWIN_XSO_INPCB) {
            if (chunk_len >= sizeof(darwin_xinpcb_n_t)) {
                darwin_xinpcb_n_t xi;
                memcpy(&xi, base + offset, sizeof(xi));
                if (xi.inp_vflag & DARWIN_INP_IPV6) {
                    snprintf(cur.netid, sizeof(cur.netid), "tcp6");
                    format_ipv6(xi.inp_laddr, xi.inp_lport, cur.src, sizeof(cur.src));
                    format_ipv6(xi.inp_faddr, xi.inp_fport, cur.dst, sizeof(cur.dst));
                    seen_mask |= DARWIN_XSO_INPCB;
                } else if (xi.inp_vflag & DARWIN_INP_IPV4) {
                    snprintf(cur.netid, sizeof(cur.netid), "tcp");
                    format_ipv4(xi.inp_laddr, xi.inp_lport, cur.src, sizeof(cur.src));
                    format_ipv4(xi.inp_faddr, xi.inp_fport, cur.dst, sizeof(cur.dst));
                    seen_mask |= DARWIN_XSO_INPCB;
                }
            }
        } else if (chunk_kind == DARWIN_XSO_TCPCB) {
            if (chunk_len >= sizeof(darwin_xtcpcb_n_t)) {
                darwin_xtcpcb_n_t xt;
                uint32_t mss;
                memcpy(&xt, base + offset, sizeof(xt));
                snprintf(cur.state, sizeof(cur.state), "%s", darwin_tcp_state_name(xt.t_state));
                cur.is_listen = (xt.t_state == DARWIN_TCPS_LISTEN) ? 1 : 0;
                cur.rtt = (xt.t_srtt > 0) ? ((double)xt.t_srtt / DARWIN_TCP_RTT_SCALE) : 0.0;
                cur.rttvar = (xt.t_rttvar > 0) ? ((double)xt.t_rttvar / DARWIN_TCP_RTTVAR_SCALE) : 0.0;
                cur.rto = (xt.t_rxtcur > 0) ? (double)xt.t_rxtcur : 0.0;
                cur.backoff = (xt.t_rxtshift > 0) ? xt.t_rxtshift : 0;
                mss = (xt.t_maxseg > 0) ? xt.t_maxseg : 1460u;
                cur.cwnd = (xt.snd_cwnd > 0) ? ((xt.snd_cwnd + mss - 1u) / mss) : 0u;
                seen_mask |= DARWIN_XSO_TCPCB;
            }
        }

        offset += chunk_len;
    }

    if (seen_mask != 0) {
        if (commit_record(&cur,
                          (seen_mask & DARWIN_XSO_SOCKET) != 0,
                          (seen_mask & DARWIN_XSO_INPCB) != 0,
                          (seen_mask & DARWIN_XSO_TCPCB) != 0,
                          filter,
                          &listen_vec, &listen_n, &listen_cap,
                          &active_vec, &active_n, &active_cap,
                          &total_matched) < 0)
            goto oom;
    }

    if (finalize_table(out, listen_vec, listen_n, active_vec, active_n, total_matched) < 0)
        goto oom;

    free(listen_vec);
    free(active_vec);
    return 0;

oom:
    free(listen_vec);
    free(active_vec);
    return -1;
}

#ifdef __APPLE__
/*
 * Public MacOSX.sdk `net.inet.tcp.pcblist64` parser (struct xinpgen + struct xtcpcb64).
 * Compiles cleanly against standard Xcode / CommandLineTools SDKs with zero private headers
 * and works under SIP enabled + net.inet.tcp.disable_access_to_stats=1.
 */
int
parse_pcblist64(const void *buf, size_t len, const char *filter, socket_table_t *out)
{
    const uint8_t *base = (const uint8_t *)buf;
    const size_t xig_min = sizeof(struct xinpgen);
    size_t offset = 0;
    struct xinpgen hdr;

    darwin_socket_stats_t *listen_vec = NULL;
    size_t listen_n = 0, listen_cap = 0;
    darwin_socket_stats_t *active_vec = NULL;
    size_t active_n = 0, active_cap = 0;
    uint32_t total_matched = 0;

    if (!out)
        return -1;

    if (!buf || len < xig_min) {
        out->count = 0;
        out->total = 0;
        out->truncated = 0;
        return 0;
    }

    memcpy(&hdr, base, sizeof(hdr));
    if (hdr.xig_len < xig_min || hdr.xig_len > len) {
        out->count = 0;
        out->total = 0;
        out->truncated = 0;
        return 0;
    }
    offset = hdr.xig_len;

    while (len - offset >= sizeof(struct xinpgen)) {
        struct xinpgen rec_hdr;
        memcpy(&rec_hdr, base + offset, sizeof(rec_hdr));
        if (rec_hdr.xig_len <= xig_min || rec_hdr.xig_len > len - offset)
            break;

        if (rec_hdr.xig_len >= sizeof(struct xtcpcb64)) {
            struct xtcpcb64 tp;
            darwin_socket_stats_t cur;
            uint32_t mss;
            int has_inpcb = 0;

            memcpy(&tp, base + offset, sizeof(tp));
            memset(&cur, 0, sizeof(cur));

            cur.so_pcb = (uint64_t)tp.xt_inp.xi_socket.so_pcb;
            cur.uid = (uint32_t)tp.xt_inp.xi_socket.so_uid;
            cur.pid = 0u; /* xtcpcb64 has no PID field; 0 = unattributed/kernel */
            cur.recvq = (tp.xt_inp.xi_socket.so_rcv.sb_cc > 0x7fffffffu)
                        ? 0x7fffffff : (int32_t)tp.xt_inp.xi_socket.so_rcv.sb_cc;
            cur.sendq = (tp.xt_inp.xi_socket.so_snd.sb_cc > 0x7fffffffu)
                        ? 0x7fffffff : (int32_t)tp.xt_inp.xi_socket.so_snd.sb_cc;

            if (tp.xt_inp.inp_vflag & INP_IPV6) {
                snprintf(cur.netid, sizeof(cur.netid), "tcp6");
                format_ipv6((const uint8_t *)&tp.xt_inp.inp_dependladdr.inp6_local,
                            tp.xt_inp.inp_lport, cur.src, sizeof(cur.src));
                format_ipv6((const uint8_t *)&tp.xt_inp.inp_dependfaddr.inp6_foreign,
                            tp.xt_inp.inp_fport, cur.dst, sizeof(cur.dst));
                has_inpcb = 1;
            } else if (tp.xt_inp.inp_vflag & INP_IPV4) {
                snprintf(cur.netid, sizeof(cur.netid), "tcp");
                format_ipv4((const uint8_t *)&tp.xt_inp.inp_dependladdr.inp46_local.ia46_addr4,
                            tp.xt_inp.inp_lport, cur.src, sizeof(cur.src));
                format_ipv4((const uint8_t *)&tp.xt_inp.inp_dependfaddr.inp46_foreign.ia46_addr4,
                            tp.xt_inp.inp_fport, cur.dst, sizeof(cur.dst));
                has_inpcb = 1;
            }

            snprintf(cur.state, sizeof(cur.state), "%s", darwin_tcp_state_name(tp.t_state));
            cur.is_listen = (tp.t_state == TCPS_LISTEN) ? 1 : 0;
            cur.rtt = (tp.t_srtt > 0) ? ((double)tp.t_srtt / DARWIN_TCP_RTT_SCALE) : 0.0;
            cur.rttvar = (tp.t_rttvar > 0) ? ((double)tp.t_rttvar / DARWIN_TCP_RTTVAR_SCALE) : 0.0;
            cur.rto = (tp.t_rxtcur > 0) ? (double)tp.t_rxtcur : 0.0;
            cur.backoff = (tp.t_rxtshift > 0) ? (int32_t)tp.t_rxtshift : 0;
            mss = (tp.t_maxseg > 0) ? (uint32_t)tp.t_maxseg : 1460u;
            cur.cwnd = (tp.snd_cwnd > 0) ? (((uint32_t)tp.snd_cwnd + mss - 1u) / mss) : 0u;

            if (commit_record(&cur, 1, has_inpcb, 1, filter,
                              &listen_vec, &listen_n, &listen_cap,
                              &active_vec, &active_n, &active_cap,
                              &total_matched) < 0)
                goto oom;
        }

        offset += rec_hdr.xig_len;
    }

    if (finalize_table(out, listen_vec, listen_n, active_vec, active_n, total_matched) < 0)
        goto oom;

    free(listen_vec);
    free(active_vec);
    return 0;

oom:
    free(listen_vec);
    free(active_vec);
    return -1;
}
#endif /* __APPLE__ */

/*
 * Darwin Sockets PMDA (Domain 154) — XNU TCP PCB types & pure-C parser API.
 *
 * Uses public MacOSX.sdk `net.inet.tcp.pcblist64` (`struct xinpgen` +
 * `struct xtcpcb64`) on macOS for zero private-SDK ABI drift, alongside
 * unconditional pure-C variable-length record parsing (`parse_pcblist_n`)
 * for Layer 3 cross-platform unit & fuzz testing on macOS, Linux, and Windows.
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
#ifndef DARWIN_PCB_H
#define DARWIN_PCB_H

#include <stddef.h>
#include <stdint.h>

#define DARWIN_SOCK_MAX_ACTIVE   512
#define DARWIN_SOCK_MAX_LISTEN   256
#define DARWIN_SOCK_MAX_TOTAL    (DARWIN_SOCK_MAX_ACTIVE + DARWIN_SOCK_MAX_LISTEN)

#define DARWIN_SOCK_ADDR_LEN     80
#define DARWIN_SOCK_STATE_LEN    16
#define DARWIN_SOCK_NETID_LEN    8
#define DARWIN_SOCK_INST_LEN     192

/* XNU TCP fixed-point RTT scales (<netinet/tcp_var.h>) */
#define DARWIN_TCP_RTT_SCALE     32.0   /* TCP_RTT_SHIFT = 5 */
#define DARWIN_TCP_RTTVAR_SCALE  16.0   /* TCP_RTTVAR_SHIFT = 4 */

/* Portable XNU XSO_* record kind constants */
#define DARWIN_XSO_SOCKET        0x001u
#define DARWIN_XSO_RCVBUF        0x002u
#define DARWIN_XSO_SNDBUF        0x004u
#define DARWIN_XSO_STATS         0x008u
#define DARWIN_XSO_INPCB         0x010u
#define DARWIN_XSO_TCPCB         0x020u

/* Portable XNU INP_* address family flags (<netinet/in_pcb.h>) */
#define DARWIN_INP_IPV4          0x01u
#define DARWIN_INP_IPV6          0x02u

/* Portable XNU TCPS_* state constants (<netinet/tcp_fsm.h>) */
#define DARWIN_TCPS_CLOSED       0
#define DARWIN_TCPS_LISTEN       1
#define DARWIN_TCPS_SYN_SENT     2
#define DARWIN_TCPS_SYN_RECEIVED 3
#define DARWIN_TCPS_ESTABLISHED  4
#define DARWIN_TCPS_CLOSE_WAIT   5
#define DARWIN_TCPS_FIN_WAIT_1   6
#define DARWIN_TCPS_CLOSING      7
#define DARWIN_TCPS_LAST_ACK     8
#define DARWIN_TCPS_FIN_WAIT_2   9
#define DARWIN_TCPS_TIME_WAIT    10

/*
 * Per-socket telemetry record exported via CLUSTER_SS (Domain 154).
 * Field types match linux_sockets / windows_sockets metrictab.c 1-to-1.
 */
typedef struct darwin_socket_stats {
    char      instname[DARWIN_SOCK_INST_LEN];
    char      netid[DARWIN_SOCK_NETID_LEN];
    char      state[DARWIN_SOCK_STATE_LEN];
    int32_t   recvq;
    int32_t   sendq;
    char      src[DARWIN_SOCK_ADDR_LEN];
    char      dst[DARWIN_SOCK_ADDR_LEN];
    uint32_t  pid;
    uint32_t  uid;
    uint32_t  cwnd;      /* congestion window in MSS segments (matches linux_sockets) */
    double    rto;
    int32_t   backoff;
    double    rtt;
    double    rttvar;
    uint64_t  so_pcb;
    int       is_listen;
} darwin_socket_stats_t;

typedef struct socket_table {
    darwin_socket_stats_t *entries;     /* heap-allocated array of kept sockets */
    size_t                 count;       /* number of kept sockets in entries[] */
    size_t                 capacity;    /* allocated capacity of entries[] */
    uint32_t               total;       /* total parsed sockets matching filter */
    uint32_t               truncated;   /* total - count (overflow counter) */
    uint32_t               max_active;  /* cap for non-LISTEN sockets (default 512) */
    uint32_t               max_listen;  /* reserved quota for LISTEN sockets (default 256) */
} socket_table_t;

/*
 * Unconditional portable wire structs for parse_pcblist_n() so Layer 3 unit &
 * fuzz tests compile identically on macOS (__APPLE__), Linux, and Windows.
 * Note: sizeof(darwin_xinpgen_t) == 24 is strictly smaller than every XSO_*
 * sub-record struct (matching XNU's netstat sentinel invariant).
 */
typedef struct darwin_xinpgen {
    uint32_t xig_len;
    uint32_t xig_count;
    uint64_t xig_gen;
    uint64_t xig_sogen;
} darwin_xinpgen_t;

typedef struct darwin_xsocket_n {
    uint32_t xso_len;
    uint32_t xso_kind;
    uint64_t xso_so;
    uint64_t so_pcb;
    uint32_t so_uid;
    int32_t  so_last_pid;
} darwin_xsocket_n_t;

typedef struct darwin_xsockbuf_n {
    uint32_t xsb_len;
    uint32_t xsb_kind;
    uint32_t sb_cc;
    uint32_t sb_hiwat;
    uint32_t sb_mbcnt;
    uint32_t sb_mbmax;
    uint32_t sb_lowat;
    uint32_t sb_flags;
    uint32_t sb_timeo;
} darwin_xsockbuf_n_t;

typedef struct darwin_xinpcb_n {
    uint32_t xi_len;
    uint32_t xi_kind;
    uint8_t  inp_vflag;
    uint8_t  _pad[3];
    uint16_t inp_lport;      /* network byte order */
    uint16_t inp_fport;      /* network byte order */
    uint8_t  inp_laddr[16];  /* IPv4 in bytes 0..3 or IPv6 in bytes 0..15 */
    uint8_t  inp_faddr[16];
} darwin_xinpcb_n_t;

typedef struct darwin_xtcpcb_n {
    uint32_t xt_len;
    uint32_t xt_kind;
    int32_t  t_state;
    int32_t  t_srtt;         /* fixed-point 1/32 ms */
    int32_t  t_rttvar;       /* fixed-point 1/16 ms */
    int32_t  t_rxtcur;       /* ms */
    int32_t  t_rxtshift;     /* backoff shift count */
    uint32_t snd_cwnd;       /* bytes */
    uint32_t t_maxseg;       /* MSS bytes (0 -> default 1460) */
} darwin_xtcpcb_n_t;

/* Pure-C parsers (zero private-SDK dependencies; unit/fuzz-tested across macOS/Linux/Windows) */
extern void socket_table_init(socket_table_t *tbl, uint32_t max_active, uint32_t max_listen);
extern void socket_table_free(socket_table_t *tbl);
extern int  parse_pcblist_n(const void *buf, size_t len, const char *filter, socket_table_t *out);
#ifdef __APPLE__
extern int  parse_pcblist64(const void *buf, size_t len, const char *filter, socket_table_t *out);
#endif
extern const char *darwin_tcp_state_name(int t_state);

/* PMDA state & refresh entry points (implemented in darwin_pcb.c) */
extern char     *ss_filter;
extern uint32_t  darwin_sock_total;
extern uint32_t  darwin_sock_truncated;

#if defined(PMAPI_H) || defined(_PMAPI_H) || defined(PCP_PMDA_H)
extern int darwin_sockets_refresh(pmInDom indom);
#endif

#endif /* DARWIN_PCB_H */

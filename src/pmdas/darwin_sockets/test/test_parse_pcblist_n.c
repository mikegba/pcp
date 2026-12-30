/*
 * Layer 3 Cross-Platform Pure-C Unit & Fuzz Test Suite for darwin_sockets
 * parse_pcblist_n() (compiles & runs on macOS, Linux, and Windows CI).
 *
 * Covers:
 * 1. NULL / empty / short / truncated / xig_len=0 / xso_len=0 / overflow buffers.
 * 2. IPv4 & IPv6 dual-stack endpoint formatting + so_last_pid=0 (kernel socket).
 * 3. Exact XNU fixed-point RTT (t_srtt / 32.0) & RTTVAR (t_rttvar / 16.0) scaling.
 * 4. Reserved 256 LISTEN quota + 512 active cap sorted worst-first (backoff -> rtt -> sendq).
 * 5. Exact total & truncated overflow counters + filter modes.
 * 6. 2,000 deterministic pseudo-random fuzz buffers (zero crashes / OOB reads).
 */

#include <assert.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "darwin_pcb.h"

typedef struct bytebuf {
    uint8_t *data;
    size_t   len;
    size_t   cap;
} bytebuf_t;

static void
bb_append(bytebuf_t *bb, const void *src, size_t n)
{
    if (bb->len + n > bb->cap) {
        size_t ncap = bb->cap ? bb->cap * 2 : 1024;
        while (ncap < bb->len + n)
            ncap *= 2;
        bb->data = (uint8_t *)realloc(bb->data, ncap);
        assert(bb->data != NULL);
        bb->cap = ncap;
    }
    memcpy(bb->data + bb->len, src, n);
    bb->len += n;
}

static uint16_t
to_be16(uint16_t host)
{
    uint16_t out;
    uint8_t *b = (uint8_t *)&out;
    b[0] = (uint8_t)((host >> 8) & 0xffu);
    b[1] = (uint8_t)(host & 0xffu);
    return out;
}

static void
append_xinpgen(bytebuf_t *bb, uint32_t count)
{
    darwin_xinpgen_t g;
    memset(&g, 0, sizeof(g));
    g.xig_len = (uint32_t)sizeof(g);
    g.xig_count = count;
    g.xig_gen = 1;
    bb_append(bb, &g, sizeof(g));
}

static void
append_socket_rec(bytebuf_t *bb,
                  uint64_t pcb_id,
                  int32_t pid,
                  uint32_t uid,
                  int is_v6,
                  const uint8_t laddr[16],
                  uint16_t lport,
                  const uint8_t faddr[16],
                  uint16_t fport,
                  int32_t state,
                  int32_t srtt_fp,
                  int32_t rttvar_fp,
                  int32_t rto_ms,
                  int32_t backoff,
                  uint32_t recvq,
                  uint32_t sendq,
                  uint32_t cwnd)
{
    darwin_xsocket_n_t xs;
    darwin_xsockbuf_n_t rsb, ssb;
    darwin_xinpcb_n_t xi;
    darwin_xtcpcb_n_t xt;

    memset(&xs, 0, sizeof(xs));
    xs.xso_len = (uint32_t)sizeof(xs);
    xs.xso_kind = DARWIN_XSO_SOCKET;
    xs.so_pcb = pcb_id;
    xs.so_uid = uid;
    xs.so_last_pid = pid;
    bb_append(bb, &xs, sizeof(xs));

    memset(&rsb, 0, sizeof(rsb));
    rsb.xsb_len = (uint32_t)sizeof(rsb);
    rsb.xsb_kind = DARWIN_XSO_RCVBUF;
    rsb.sb_cc = recvq;
    bb_append(bb, &rsb, sizeof(rsb));

    memset(&ssb, 0, sizeof(ssb));
    ssb.xsb_len = (uint32_t)sizeof(ssb);
    ssb.xsb_kind = DARWIN_XSO_SNDBUF;
    ssb.sb_cc = sendq;
    bb_append(bb, &ssb, sizeof(ssb));

    memset(&xi, 0, sizeof(xi));
    xi.xi_len = (uint32_t)sizeof(xi);
    xi.xi_kind = DARWIN_XSO_INPCB;
    xi.inp_vflag = is_v6 ? DARWIN_INP_IPV6 : DARWIN_INP_IPV4;
    xi.inp_lport = to_be16(lport);
    xi.inp_fport = to_be16(fport);
    memcpy(xi.inp_laddr, laddr, 16);
    memcpy(xi.inp_faddr, faddr, 16);
    bb_append(bb, &xi, sizeof(xi));

    memset(&xt, 0, sizeof(xt));
    xt.xt_len = (uint32_t)sizeof(xt);
    xt.xt_kind = DARWIN_XSO_TCPCB;
    xt.t_state = state;
    xt.t_srtt = srtt_fp;
    xt.t_rttvar = rttvar_fp;
    xt.t_rxtcur = rto_ms;
    xt.t_rxtshift = backoff;
    xt.snd_cwnd = cwnd;
    bb_append(bb, &xt, sizeof(xt));
}

static void
test_malformed_and_truncated_buffers(void)
{
    socket_table_t tbl;
    socket_table_init(&tbl, 512, 256);

    /* NULL & empty */
    assert(parse_pcblist_n(NULL, 0, "state all", &tbl) == 0);
    assert(tbl.count == 0 && tbl.total == 0 && tbl.truncated == 0);

    /* xig_len == 0 (must NOT infinite-loop!) */
    uint8_t zero_buf[64];
    memset(zero_buf, 0, sizeof(zero_buf));
    assert(parse_pcblist_n(zero_buf, sizeof(zero_buf), "state all", &tbl) == 0);
    assert(tbl.count == 0);

    /* Valid header followed by xso_len == 0 and xso_len == 0xffffffff (overflow) */
    bytebuf_t bb = {0};
    append_xinpgen(&bb, 1);
    uint32_t bad_zero[2] = {0u, DARWIN_XSO_SOCKET};
    bb_append(&bb, bad_zero, sizeof(bad_zero));
    assert(parse_pcblist_n(bb.data, bb.len, "state all", &tbl) == 0);
    assert(tbl.count == 0);

    bb.len = 0;
    append_xinpgen(&bb, 1);
    uint32_t bad_ovf[2] = {0xffffffffu, DARWIN_XSO_SOCKET};
    bb_append(&bb, bad_ovf, sizeof(bad_ovf));
    assert(parse_pcblist_n(bb.data, bb.len, "state all", &tbl) == 0);
    assert(tbl.count == 0);

    free(bb.data);
    socket_table_free(&tbl);
}

static void
test_ipv4_ipv6_rtt_scaling_and_kernel_pid0(void)
{
    bytebuf_t bb = {0};
    socket_table_t tbl;
    socket_table_init(&tbl, 512, 256);

    uint8_t v4_loc[16] = {127, 0, 0, 1};
    uint8_t v4_rem[16] = {10, 0, 0, 5};
    uint8_t v6_loc[16] = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1};
    uint8_t v6_rem[16] = {0x20,0x01,0x0d,0xb8,0,0,0,0,0,0,0,0,0,0,0,2};

    append_xinpgen(&bb, 2);
    /* IPv4 ESTAB: t_srtt = 400 -> 400 / 32.0 = 12.5 ms; t_rttvar = 40 -> 40 / 16.0 = 2.5 ms */
    append_socket_rec(&bb, 0x1001, 4242, 501, 0, v4_loc, 51234, v4_rem, 443,
                      DARWIN_TCPS_ESTABLISHED, 400, 40, 240, 2, 1024, 8192, 65536);
    /* IPv6 LISTEN with so_last_pid == 0 (kernel/unowned socket) */
    append_socket_rec(&bb, 0x1002, 0, 0, 1, v6_loc, 8765, v6_rem, 0,
                      DARWIN_TCPS_LISTEN, 0, 0, 0, 0, 0, 0, 0);
    append_xinpgen(&bb, 2);

    /* Verify trailing xinpgen sentinel NEVER corrupts last socket when xig_count in {1,2,4,8,16,32}! */
    assert(parse_pcblist_n(bb.data, bb.len, "state all", &tbl) == 0);
    assert(tbl.count == 2 && tbl.total == 2 && tbl.truncated == 0);
    assert(tbl.entries[0].recvq == 0 && tbl.entries[0].sendq == 0);

    /* Truncate last 5 bytes of trailing xinpgen: valid records still parsed safely */
    assert(parse_pcblist_n(bb.data, bb.len - 5, "state all", &tbl) == 0);
    assert(tbl.count == 2 && tbl.total == 2 && tbl.truncated == 0);

    /* Entry 0 is LISTEN (reserved quota goes first), Entry 1 is active ESTAB */
    assert(strcmp(tbl.entries[0].netid, "tcp6") == 0);
    assert(strcmp(tbl.entries[0].state, "LISTEN") == 0);
    assert(strcmp(tbl.entries[0].src, "[::1]:8765") == 0);
    assert(tbl.entries[0].pid == 0u);
    assert(tbl.entries[0].recvq == 0);

    assert(strcmp(tbl.entries[1].netid, "tcp") == 0);
    assert(strcmp(tbl.entries[1].state, "ESTAB") == 0);
    assert(strcmp(tbl.entries[1].src, "127.0.0.1:51234") == 0);
    assert(strcmp(tbl.entries[1].dst, "10.0.0.5:443") == 0);
    assert(tbl.entries[1].pid == 4242u);
    assert(tbl.entries[1].uid == 501u);
    assert(fabs(tbl.entries[1].rtt - 12.5) < 1e-6);
    assert(fabs(tbl.entries[1].rttvar - 2.5) < 1e-6);
    assert(fabs(tbl.entries[1].rto - 240.0) < 1e-6);
    assert(tbl.entries[1].backoff == 2);
    assert(tbl.entries[1].recvq == 1024);
    assert(tbl.entries[1].sendq == 8192);
    /* cwnd converted to MSS segments: ceil(65536 / 1460) == 45 */
    assert(tbl.entries[1].cwnd == 45u);
    assert(strstr(tbl.entries[1].instname, "tcp/127.0.0.1:51234<->10.0.0.5:443") != NULL);

    /* Filter modes: case-insensitive + connected excludes LISTEN and CLOSE */
    assert(parse_pcblist_n(bb.data, bb.len, "STATE LISTENING", &tbl) == 0);
    assert(tbl.count == 1 && tbl.total == 1 && tbl.entries[0].is_listen == 1);
    assert(parse_pcblist_n(bb.data, bb.len, "state connected", &tbl) == 0);
    assert(tbl.count == 1 && tbl.total == 1 && strcmp(tbl.entries[0].state, "ESTAB") == 0);

    free(bb.data);

    /* Regression test: XSO_TCPCB arriving BEFORE XSO_INPCB + xig_count in {1,2,4,8,16,32} */
    {
        uint32_t counts[] = {1u, 2u, 4u, 8u, 16u, 32u};
        for (size_t ci = 0; ci < sizeof(counts) / sizeof(counts[0]); ci++) {
            bytebuf_t ob = {0};
            darwin_xtcpcb_n_t xt;
            darwin_xinpcb_n_t xi;
            darwin_xsocket_n_t xs;

            append_xinpgen(&ob, counts[ci]);
            memset(&xt, 0, sizeof(xt));
            xt.xt_len = (uint32_t)sizeof(xt);
            xt.xt_kind = DARWIN_XSO_TCPCB;
            xt.t_state = DARWIN_TCPS_ESTABLISHED;
            xt.t_srtt = 320;
            ob.len += 0;
            bb_append(&ob, &xt, sizeof(xt));

            memset(&xi, 0, sizeof(xi));
            xi.xi_len = (uint32_t)sizeof(xi);
            xi.xi_kind = DARWIN_XSO_INPCB;
            xi.inp_vflag = DARWIN_INP_IPV4;
            xi.inp_lport = to_be16(9000);
            xi.inp_fport = to_be16(443);
            memcpy(xi.inp_laddr, v4_loc, 16);
            memcpy(xi.inp_faddr, v4_rem, 16);
            bb_append(&ob, &xi, sizeof(xi));

            memset(&xs, 0, sizeof(xs));
            xs.xso_len = (uint32_t)sizeof(xs);
            xs.xso_kind = DARWIN_XSO_SOCKET;
            xs.so_pcb = 0x5555;
            xs.so_uid = 501;
            xs.so_last_pid = 777;
            bb_append(&ob, &xs, sizeof(xs));

            append_xinpgen(&ob, counts[ci]);

            assert(parse_pcblist_n(ob.data, ob.len, "state all", &tbl) == 0);
            assert(tbl.count == 1);
            assert(tbl.entries[0].recvq == 0 && tbl.entries[0].sendq == 0);
            assert(strstr(tbl.entries[0].instname, "tcp/127.0.0.1:9000<->10.0.0.5:443") != NULL);
            free(ob.data);
        }
    }

    socket_table_free(&tbl);
}

static void
test_listen_quota_and_active_worst_first_cap(void)
{
    bytebuf_t bb = {0};
    socket_table_t tbl;
    socket_table_init(&tbl, 512, 256);

    uint8_t v4_loc[16] = {10, 1, 2, 3};
    uint8_t v4_rem[16] = {10, 9, 8, 7};

    /* Push 300 LISTEN sockets + 700 active ESTAB sockets (1,000 total) */
    append_xinpgen(&bb, 1000);
    for (uint32_t i = 0; i < 300; i++) {
        append_socket_rec(&bb, 0x2000 + i, 100 + (int32_t)i, 0, 0,
                          v4_loc, (uint16_t)(8000 + i), v4_rem, 0,
                          DARWIN_TCPS_LISTEN, 0, 0, 0, 0, 0, 0, 0);
    }
    for (uint32_t i = 0; i < 700; i++) {
        int32_t backoff = (i == 699) ? 5 : ((i == 698) ? 3 : 0);
        int32_t srtt_fp = (int32_t)(i * 32); /* 0..699 ms */
        append_socket_rec(&bb, 0x3000 + i, 2000 + (int32_t)i, 501, 0,
                          v4_loc, (uint16_t)(30000 + (i % 10000)), v4_rem, 443,
                          DARWIN_TCPS_ESTABLISHED, srtt_fp, 16, 200, backoff, 0, i * 10, 14600);
    }
    append_xinpgen(&bb, 1000);

    assert(parse_pcblist_n(bb.data, bb.len, "state all", &tbl) == 0);
    /* Must keep exactly 256 LISTEN + 512 active = 768 sockets; total=1000, truncated=232 */
    assert(tbl.total == 1000u);
    assert(tbl.count == 768u);
    assert(tbl.truncated == 232u);

    size_t listen_kept = 0;
    for (size_t i = 0; i < tbl.count; i++) {
        if (tbl.entries[i].is_listen)
            listen_kept++;
    }
    assert(listen_kept == 256u);

    /* Worst active socket (backoff=5) MUST be first active entry (index 256), second is backoff=3 */
    assert(tbl.entries[256].backoff == 5);
    assert(tbl.entries[257].backoff == 3);
    /* Third active socket has highest RTT among backoff=0 sockets (i=697 -> rtt=697.0 ms) */
    assert(tbl.entries[258].backoff == 0);
    assert(fabs(tbl.entries[258].rtt - 697.0) < 1e-6);

    free(bb.data);
    socket_table_free(&tbl);
}

static void
test_deterministic_fuzz(void)
{
    socket_table_t tbl;
    socket_table_init(&tbl, 64, 32);
    uint32_t rng = 0x13579bdfu;
    uint8_t buf[512];

    for (int iter = 0; iter < 2000; iter++) {
        size_t len = (size_t)(rng % sizeof(buf));
        for (size_t i = 0; i < len; i++) {
            rng = rng * 1664525u + 1013904223u;
            buf[i] = (uint8_t)(rng >> 24);
        }
        int rc = parse_pcblist_n(buf, len, "state all", &tbl);
        assert(rc == 0);
        assert(tbl.count <= 96u);
        assert(tbl.truncated <= tbl.total);
    }

    socket_table_free(&tbl);
}

int
main(void)
{
    test_malformed_and_truncated_buffers();
    test_ipv4_ipv6_rtt_scaling_and_kernel_pid0();
    test_listen_quota_and_active_worst_first_cap();
    test_deterministic_fuzz();
    printf("PASS: darwin_sockets parse_pcblist_n unit & fuzz suite (2000 fuzz iters)\n");
    return 0;
}

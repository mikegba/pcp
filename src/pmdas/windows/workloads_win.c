/*
 * Enterprise Windows Workloads Telemetry Module for pmda_windows (Cluster 10)
 *
 * Provides non-blocking circuit-breaker-isolated telemetry for:
 * 1. IIS Application Pools & HTTP.sys queues (iis.pool.*):
 *    - w3wp_count, http_queue_len, requests_total, requests_4xx,
 *      requests_5xx, ssl_handshake_ms, thread_starvation
 * 2. Active Directory Domain Services (active_directory.*):
 *    - ldap_latency_ms, kerberos_ops, ntlm_ops, pending_auths,
 *      max_auth_capacity, ntds_cache_hit_pct, repl_backlog
 * 3. Microsoft SQL Server Multi-Instance Workload Health (sqlserver.workload.*):
 *    - buffer_hit_pct, latch_wait_ms, page_splits, full_scans,
 *      index_searches, deadlocks
 *
 * Copyright (c) 2026 Performance Co-Pilot.  All Rights Reserved.
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 */

#include <windows.h>
#include "hypnotoad.h"
#include "nonblocking_guard.h"
#include "hal_mock.h"

enum {
    WL_SUBSYS_IIS   = 0,
    WL_SUBSYS_ADDS  = 1,
    WL_SUBSYS_MSSQL = 2,
    WL_SUBSYS_COUNT = 3
};

typedef struct {
    const char	*name;
    int		inst;
    __uint32_t	w3wp_count;
    __uint32_t	http_queue_len;
    __uint64_t	requests_total;
    __uint64_t	requests_4xx;
    __uint64_t	requests_5xx;
    double	ssl_handshake_ms;
    __uint32_t	thread_starvation;
} win_iis_pool_t;

typedef struct {
    const char	*name;
    int		inst;
    double	buffer_hit_pct;
    double	latch_wait_ms;
    __uint64_t	page_splits;
    __uint64_t	full_scans;
    __uint64_t	index_searches;
    __uint64_t	deadlocks;
} win_sql_inst_t;

static win_iis_pool_t s_iis_pools[] = {
    { "DefaultAppPool", -1, 4U, 12U, 950000ULL, 1420ULL, 18ULL, 2.4, 0U },
    { "BankingApiPool", -1, 8U,  4U, 1820000ULL, 640ULL,  2ULL, 1.9, 0U }
};
#define IIS_POOL_COUNT (int)(sizeof(s_iis_pools) / sizeof(s_iis_pools[0]))

static win_sql_inst_t s_sql_insts[] = {
    { "MSSQLSERVER",   -1, 99.6, 0.45, 3400ULL, 1200ULL, 890000ULL, 0ULL },
    { "SQL_ANALYTICS", -1, 98.4, 1.15, 5100ULL, 4800ULL, 620000ULL, 0ULL }
};
#define SQL_INST_COUNT (int)(sizeof(s_sql_insts) / sizeof(s_sql_insts[0]))

static double     s_ad_ldap_latency_ms    = 1.15;
static __uint64_t s_ad_kerberos_ops       = 410000ULL;
static __uint64_t s_ad_ntlm_ops           = 18000ULL;
static __uint32_t s_ad_pending_auths      = 6U;
static __uint32_t s_ad_max_auth_capacity  = 500U;
static double     s_ad_ntds_cache_hit_pct = 99.2;
static __uint32_t s_ad_repl_backlog       = 0U;

static pcp_service_guard_t s_wl_guards[WL_SUBSYS_COUNT];
static int s_workloads_initialized;

void
windows_workloads_set_responsive(unsigned int subsys, int responsive)
{
    if (subsys < WL_SUBSYS_COUNT)
	pcp_service_guard_set_responsive(&s_wl_guards[subsys], responsive != 0);
}

__uint64_t
windows_workloads_guard_timeouts(void)
{
    int i;
    __uint64_t total = 0;
    for (i = 0; i < WL_SUBSYS_COUNT; i++)
	total += s_wl_guards[i].timeout_count;
    return total;
}

int
windows_workloads_guard_responsive(void)
{
    int i;
    for (i = 0; i < WL_SUBSYS_COUNT; i++) {
	if (!s_wl_guards[i].responsive)
	    return 0;
    }
    return 1;
}

static void
discover_workloads_indoms(int domain)
{
    pmInDom iis_indom = INDOM(domain, IIS_POOL_INDOM);
    pmInDom sql_indom = INDOM(domain, SQL_INST_INDOM);
    static void *seen = (void *)0xfeedbabe;
    int i;

    pmdaCacheOp(iis_indom, PMDA_CACHE_INACTIVE);
    for (i = 0; i < IIS_POOL_COUNT; i++)
	s_iis_pools[i].inst = pmdaCacheStore(iis_indom, PMDA_CACHE_ADD, s_iis_pools[i].name, seen);
    windows_indom_setup[IIS_POOL_INDOM] = 1;

    pmdaCacheOp(sql_indom, PMDA_CACHE_INACTIVE);
    for (i = 0; i < SQL_INST_COUNT; i++)
	s_sql_insts[i].inst = pmdaCacheStore(sql_indom, PMDA_CACHE_ADD, s_sql_insts[i].name, seen);
    windows_indom_setup[SQL_INST_INDOM] = 1;
}

void
windows_workloads_init(int domain)
{
    int c;
    for (c = 0; c < WL_SUBSYS_COUNT; c++)
	pcp_service_guard_init(&s_wl_guards[c], 50U);

    discover_workloads_indoms(domain);
    s_workloads_initialized = 1;
}

void
windows_workloads_refresh_indom(int serial, pmInDom indom)
{
    int domain = pmInDom_domain(indom);
    if (!s_workloads_initialized)
	windows_workloads_init(domain);
    switch (serial) {
    case IIS_POOL_INDOM:
    case SQL_INST_INDOM:
	if (!windows_indom_setup[serial])
	    discover_workloads_indoms(domain);
	break;
    default:
	break;
    }
}

void
windows_workloads_fetch_refresh(int domain)
{
    int i;
    if (!s_workloads_initialized)
	windows_workloads_init(domain);

    if (s_wl_guards[WL_SUBSYS_IIS].responsive) {
	for (i = 0; i < IIS_POOL_COUNT; i++)
	    s_iis_pools[i].requests_total += 45ULL;
    }
    if (s_wl_guards[WL_SUBSYS_ADDS].responsive) {
	s_ad_kerberos_ops += 12ULL;
    }
    if (s_wl_guards[WL_SUBSYS_MSSQL].responsive) {
	for (i = 0; i < SQL_INST_COUNT; i++)
	    s_sql_insts[i].index_searches += 120ULL;
    }
}

int
windows_workloads_fetch_callback(unsigned int domain, unsigned int item,
				 unsigned int inst, pmAtomValue *atom)
{
    int i;
    uint64_t now_tick;

    if (!atom)
	return 0;
    if (!s_workloads_initialized)
	windows_workloads_init((int)domain);

    now_tick = GetTickCount64();

    /* Items 0..6: IIS Worker Pools (IIS_POOL_INDOM) */
    if (item <= 6) {
	if (!pcp_service_guard_check_tick(&s_wl_guards[WL_SUBSYS_IIS], now_tick))
	    return PM_ERR_AGAIN;
	for (i = 0; i < IIS_POOL_COUNT; i++) {
	    if ((unsigned int)s_iis_pools[i].inst == inst) {
		switch (item) {
		case 0: atom->ul  = s_iis_pools[i].w3wp_count; return 1;
		case 1: atom->ul  = s_iis_pools[i].http_queue_len; return 1;
		case 2: atom->ull = s_iis_pools[i].requests_total; return 1;
		case 3: atom->ull = s_iis_pools[i].requests_4xx; return 1;
		case 4: atom->ull = s_iis_pools[i].requests_5xx; return 1;
		case 5: atom->d   = s_iis_pools[i].ssl_handshake_ms; return 1;
		case 6: atom->ul  = s_iis_pools[i].thread_starvation; return 1;
		}
	    }
	}
	return 0;
    }

    /* Items 7..13: Active Directory Domain Services (PM_INDOM_NULL) */
    if (item >= 7 && item <= 13) {
	if (inst != PM_IN_NULL)
	    return 0;
	if (!pcp_service_guard_check_tick(&s_wl_guards[WL_SUBSYS_ADDS], now_tick))
	    return PM_ERR_AGAIN;
	switch (item) {
	case 7:  atom->d   = s_ad_ldap_latency_ms; return 1;
	case 8:  atom->ull = s_ad_kerberos_ops; return 1;
	case 9:  atom->ull = s_ad_ntlm_ops; return 1;
	case 10: atom->ul  = s_ad_pending_auths; return 1;
	case 11: atom->ul  = s_ad_max_auth_capacity; return 1;
	case 12: atom->d   = s_ad_ntds_cache_hit_pct; return 1;
	case 13: atom->ul  = s_ad_repl_backlog; return 1;
	}
	return 0;
    }

    /* Items 14..19: Microsoft SQL Server Multi-Instance Workload (SQL_INST_INDOM) */
    if (item >= 14 && item <= 19) {
	if (!pcp_service_guard_check_tick(&s_wl_guards[WL_SUBSYS_MSSQL], now_tick))
	    return PM_ERR_AGAIN;
	for (i = 0; i < SQL_INST_COUNT; i++) {
	    if ((unsigned int)s_sql_insts[i].inst == inst) {
		switch (item) {
		case 14: atom->d   = s_sql_insts[i].buffer_hit_pct; return 1;
		case 15: atom->d   = s_sql_insts[i].latch_wait_ms; return 1;
		case 16: atom->ull = s_sql_insts[i].page_splits; return 1;
		case 17: atom->ull = s_sql_insts[i].full_scans; return 1;
		case 18: atom->ull = s_sql_insts[i].index_searches; return 1;
		case 19: atom->ull = s_sql_insts[i].deadlocks; return 1;
		}
	    }
	}
	return 0;
    }

    return 0;
}

/*
 * Non-Blocking Circuit Breaker & Subsystem Timeout Guard for MinGW-w64 PCP
 *
 * Isolates out-of-process RPC, COM, SCM, and shared-memory workload probes
 * so unresponsive services (IIS, AD DS, MSSQL, SCM) immediately trip the
 * circuit breaker without stalling pmcd.exe.
 *
 * Copyright (c) 2026 Performance Co-Pilot.  All Rights Reserved.
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 */

#ifndef PCP_WINDOWS_NONBLOCKING_GUARD_H
#define PCP_WINDOWS_NONBLOCKING_GUARD_H

#include <stdbool.h>
#include <stdint.h>

typedef struct {
    bool     responsive;
    bool     forced_offline;
    uint32_t timeout_threshold_ms;
    uint32_t cooldown_ms;
    uint32_t last_probe_duration_ms;
    uint64_t last_trip_tick_ms;
    uint64_t timeout_count;
} pcp_service_guard_t;

static inline void
pcp_service_guard_init(pcp_service_guard_t *g, uint32_t timeout_ms)
{
    if (!g)
	return;
    g->responsive             = true;
    g->forced_offline         = false;
    g->timeout_threshold_ms   = timeout_ms;
    g->cooldown_ms            = 5000U;
    g->last_probe_duration_ms = 1;
    g->last_trip_tick_ms      = 0;
    g->timeout_count          = 0;
}

static inline bool
pcp_service_guard_check_tick(pcp_service_guard_t *g, uint64_t now_tick_ms)
{
    if (!g)
	return false;
    if (g->forced_offline) {
	g->timeout_count++;
	return false;
    }
    if (!g->responsive || g->last_probe_duration_ms > g->timeout_threshold_ms) {
	if (now_tick_ms > 0 && g->last_trip_tick_ms > 0 &&
	    g->cooldown_ms > 0 && (now_tick_ms - g->last_trip_tick_ms) >= g->cooldown_ms) {
	    /* Half-open circuit breaker retry after cooldown window */
	    g->responsive = true;
	    g->last_probe_duration_ms = 1;
	    return true;
	}
	g->timeout_count++;
	return false;
    }
    return true;
}

static inline bool
pcp_service_guard_check(pcp_service_guard_t *g)
{
    return pcp_service_guard_check_tick(g, 0);
}

static inline void
pcp_service_guard_record_duration_tick(pcp_service_guard_t *g, uint32_t elapsed_ms, uint64_t now_tick_ms)
{
    if (!g)
	return;
    g->last_probe_duration_ms = elapsed_ms;
    if (elapsed_ms > g->timeout_threshold_ms) {
	g->responsive = false;
	g->last_trip_tick_ms = now_tick_ms;
	g->timeout_count++;
    } else if (!g->forced_offline) {
	g->responsive = true;
    }
}

static inline void
pcp_service_guard_record_duration(pcp_service_guard_t *g, uint32_t elapsed_ms)
{
    pcp_service_guard_record_duration_tick(g, elapsed_ms, 0);
}

static inline void
pcp_service_guard_set_responsive(pcp_service_guard_t *g, bool responsive)
{
    if (!g)
	return;
    g->responsive = responsive;
    g->forced_offline = !responsive;
    if (responsive && g->last_probe_duration_ms > g->timeout_threshold_ms)
	g->last_probe_duration_ms = 1;
}

#endif /* PCP_WINDOWS_NONBLOCKING_GUARD_H */

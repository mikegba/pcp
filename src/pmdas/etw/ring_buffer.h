/*
 * Lock-Free SPSC Circular Ring Buffer for High-Throughput ETW Telemetry
 *
 * Decouples asynchronous real-time Windows Kernel ETW consumer callbacks
 * (>100,000 events/sec) from synchronous PMDA fetch requests with zero locks
 * and zero dynamic memory allocations.
 *
 * Copyright (c) 2026 Performance Co-Pilot.  All Rights Reserved.
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 */

#ifndef PCP_ETW_RING_BUFFER_H
#define PCP_ETW_RING_BUFFER_H

#include <stdbool.h>
#include <stdint.h>
#include <windows.h>

#define PCP_RING_BUFFER_CAPACITY 4096U /* Must be a power of 2 */
#define PCP_RING_BUFFER_MASK     (PCP_RING_BUFFER_CAPACITY - 1U)

enum {
    ETW_PROVIDER_DISK    = 0,
    ETW_PROVIDER_NETWORK = 1,
    ETW_PROVIDER_MEMORY  = 2
};

typedef struct {
    uint32_t event_provider; /* ETW_PROVIDER_DISK / NETWORK / MEMORY */
    uint32_t event_opcode;
    uint32_t process_id;
    uint32_t value_u32;
    uint64_t value_u64;
    double   latency_us;
} pcp_etw_event_t;

typedef struct {
    volatile LONG    write_idx;
    volatile LONG    read_idx;
    volatile int64_t dropped_events;
    pcp_etw_event_t  slots[PCP_RING_BUFFER_CAPACITY];
} pcp_etw_ring_t;

static inline void
pcp_etw_ring_init(pcp_etw_ring_t *ring)
{
    if (!ring)
	return;
    ring->write_idx      = 0;
    ring->read_idx       = 0;
    ring->dropped_events = 0;
}

static inline bool
pcp_etw_ring_push(pcp_etw_ring_t *ring, const pcp_etw_event_t *ev)
{
    LONG w, r;

    if (!ring || !ev)
	return false;

    w = ring->write_idx;
    r = ring->read_idx;

    if ((uint32_t)(w - r) >= PCP_RING_BUFFER_CAPACITY) {
	__sync_fetch_and_add(&ring->dropped_events, 1);
	return false;
    }

    ring->slots[(uint32_t)w & PCP_RING_BUFFER_MASK] = *ev;
    __sync_synchronize();
    ring->write_idx = w + 1;
    return true;
}

static inline bool
pcp_etw_ring_pop(pcp_etw_ring_t *ring, pcp_etw_event_t *out_ev)
{
    LONG r, w;

    if (!ring || !out_ev)
	return false;

    r = ring->read_idx;
    w = ring->write_idx;

    if (r == w)
	return false;

    *out_ev = ring->slots[(uint32_t)r & PCP_RING_BUFFER_MASK];
    __sync_synchronize();
    ring->read_idx = r + 1;
    return true;
}

#endif /* PCP_ETW_RING_BUFFER_H */

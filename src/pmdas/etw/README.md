# etw

## Overview

Performance Metrics Domain Agent (PMDA) for `etw`, collecting and exporting `etw` subsystem metrics to `pmcd` (`event.h, ring_buffer.h, util.h, event.c`).

## Interface

- `[event.h:etw_event_t]` — typedef structure/enum
- `[event.h:DEFAULT_MAXMEM]` — macro / constant definition
- `[event.h:event_init]` — public declaration
- `[event.h:event_shutdown]` — public declaration
- `[event.h:event_decoder]` — public declaration
- `[event.h:event_table_lookup]` — public declaration
- `[event.h:event_queue_lock]` — public declaration
- `[event.h:event_queue_unlock]` — public declaration
- `[event.h:etw_ring_ingest_event]` — public declaration
- `[event.h:etw_ring_drain]` — public declaration
- `[event.h:etw_ring_init_state]` — public declaration
- `[event.h:etw_fetchCallBack]` — public declaration
- `[ring_buffer.h:pcp_etw_event_t]` — typedef structure/enum
- `[ring_buffer.h:pcp_etw_ring_t]` — typedef structure/enum
- `[ring_buffer.h:PCP_RING_BUFFER_CAPACITY]` — macro / constant definition
- `[ring_buffer.h:PCP_RING_BUFFER_MASK]` — macro / constant definition
- `[ring_buffer.h:pcp_etw_ring_init]` — public declaration
- `[ring_buffer.h:pcp_etw_ring_push]` — public declaration
- `[ring_buffer.h:pcp_etw_ring_pop]` — public declaration
- `[util.h:dumpKernelTraceFlags]` — public declaration

## Invariants

- `[pmda.c:PM_ERR_VALUE]` — PCP error boundary check
- `[pmda.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant
- `[tdhconsume.c:getopt]` — CLI option validation invariant

## Side Effects

- `[event.c:open]` — performs local filesystem or procfs/sysfs I/O
- `[pmda.c:pmdaDSO]` — registers PMDA with PMCD and processes metric fetch/instance PDUs

## Verification

- Run: `cd qa && ./check`

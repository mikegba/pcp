# src

## Overview

Submodule `src` for the `statsd` PMDA (`aggregator-metric-counter.h, aggregator-metric-duration-exact.h, aggregator-metric-duration-hdr.h, aggregator-metric-duration.h`).

## Interface

- `[aggregator-metric-counter.h:AGGREGATOR_COUNTER_]` — macro / constant definition
- `[aggregator-metric-counter.h:create_counter_value]` — public declaration
- `[aggregator-metric-counter.h:update_counter_value]` — public declaration
- `[aggregator-metric-counter.h:print_counter_metric_value]` — public declaration
- `[aggregator-metric-counter.h:print_counter_metric]` — public declaration
- `[aggregator-metric-counter.h:free_counter_value]` — public declaration
- `[aggregator-metric-duration-exact.h:exact_duration_collection]` — typedef structure/enum
- `[aggregator-metric-duration-exact.h:AGGREGATOR_DURATION_EXACT_]` — macro / constant definition
- `[aggregator-metric-duration-exact.h:create_exact_duration_value]` — public declaration
- `[aggregator-metric-duration-exact.h:update_exact_duration_value]` — public declaration
- `[aggregator-metric-duration-exact.h:remove_exact_duration_item]` — public declaration
- `[aggregator-metric-duration-exact.h:get_exact_duration_instance]` — public declaration
- `[aggregator-metric-duration-exact.h:print_exact_duration_value]` — public declaration
- `[aggregator-metric-duration-exact.h:free_exact_duration_value]` — public declaration
- `[aggregator-metric-duration-hdr.h:AGGREGATOR_DURATION_HDR_]` — macro / constant definition
- `[aggregator-metric-duration-hdr.h:create_hdr_duration_value]` — public declaration
- `[aggregator-metric-duration-hdr.h:update_hdr_duration_value]` — public declaration
- `[aggregator-metric-duration-hdr.h:get_hdr_histogram_duration_instance]` — public declaration
- `[aggregator-metric-duration-hdr.h:print_hdr_duration_value]` — public declaration
- `[aggregator-metric-duration-hdr.h:free_hdr_duration_value]` — public declaration

## Invariants

- `[config-reader.h:pmdaInterface]` — PMDA domain and interface version negotiation invariant
- `[aggregator-metric-labels.c:pthread_mutex_lock]` — thread-safety synchronization invariant
- `[aggregator-metrics.c:pthread_mutex_lock]` — thread-safety synchronization invariant
- `[aggregator-stats.c:pthread_mutex_lock]` — thread-safety synchronization invariant
- `[aggregators.c:pthread_mutex_lock]` — thread-safety synchronization invariant
- `[config-reader.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant
- `[network-listener.c:getopt]` — CLI option validation invariant
- `[pmda-callbacks.c:pthread_mutex_lock]` — thread-safety synchronization invariant
- `[pmda-callbacks.c:PM_ERR_PMID]` — PCP error boundary check
- `[pmdastatsd.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant

## Side Effects

- `[aggregator-stats.h:write]` — performs local filesystem or procfs/sysfs I/O
- `[config-reader.h:write]` — performs local filesystem or procfs/sysfs I/O
- `[aggregator-metrics.c:fopen]` — performs local filesystem or procfs/sysfs I/O
- `[aggregator-stats.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[aggregators.c:signal]` — installs process signal handlers
- `[config-reader.c:listen]` — performs network / IPC socket I/O
- `[config-reader.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[network-listener.c:socket]` — performs network / IPC socket I/O
- `[network-listener.c:signal]` — installs process signal handlers
- `[pmda-callbacks.c:write]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

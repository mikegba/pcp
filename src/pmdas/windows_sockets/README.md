# windows_sockets

## Overview

Performance Metrics Domain Agent (PMDA) for `windows_sockets`, collecting and exporting `windows_sockets` subsystem metrics to `pmcd` (`cluster.h, indom.h, ss_stats.h, metrictab.c`).

## Interface

- `[indom.h:sockets_indom]` — public declaration
- `[ss_stats.h:ss_stats_t]` — typedef structure/enum
- `[ss_stats.h:SZ_ADDR_PORT]` — macro / constant definition
- `[ss_stats.h:ss_refresh]` — public declaration
- `[ss_stats.h:ss_parse]` — public declaration
- `[metrictab.c:metrictable]` — `pmdaMetric` descriptor table
- `[pmda.c:sockets_indom]` — public function
- `[pmda.c:sockets_check_filter]` — public function
- `[pmda.c:sockets_init]` — public function
- `[pmda.c:windows_sockets_init]` — public function
- `[pmda.c:main]` — CLI entry point
- `[pmda.c:metrictable]` — `pmdaMetric` descriptor table
- `[pmda.c:indomtable]` — `pmdaIndom` descriptor table
- `[pmda.c:longopts]` — `pmLongOptions` descriptor table
- `[ss_parse.c:ss_parse]` — public function
- `[ss_refresh.c:pid_uid_cache_t]` — typedef structure/enum
- `[ss_refresh.c:ss_refresh]` — public function

## Invariants

- `[pmda.c:PM_ERR_INST]` — PCP error boundary check
- `[pmda.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant
- `[ss_parse.c:PM_ERR_CONV]` — PCP error boundary check

## Side Effects

- `[cluster.h:socket]` — performs network / IPC socket I/O
- `[ss_stats.h:socket]` — performs network / IPC socket I/O
- `[pmda.c:pmdaDSO]` — registers PMDA with PMCD and processes metric fetch/instance PDUs
- `[pmda.c:open]` — performs local filesystem or procfs/sysfs I/O
- `[ss_parse.c:socket]` — performs network / IPC socket I/O
- `[ss_refresh.c:socket]` — performs network / IPC socket I/O
- `[ss_refresh.c:fopen]` — performs local filesystem or procfs/sysfs I/O
- `[ss_refresh.c:system]` — spawns external child processes

## Verification

- Run: `cd qa && ./check`

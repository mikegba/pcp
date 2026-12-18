# cifs

## Overview

Performance Metrics Domain Agent (PMDA) for `cifs`, collecting and exporting `cifs` subsystem metrics to `pmcd` (`pmdacifs.h, stats.h, pmda.c, stats.c`).

## Interface

- `[pmdacifs.h:cifs_fs]` — data structure / class definition
- `[pmdacifs.h:INDOM]` — macro / constant definition
- `[pmdacifs.h:cifs_indom]` — public declaration
- `[pmdacifs.h:metrictable_size]` — public declaration
- `[pmdacifs.h:strtrim]` — public declaration
- `[pmdacifs.h:metrictable]` — `pmdaMetric` descriptor table
- `[stats.h:fs_stats]` — data structure / class definition
- `[stats.h:debug_server_stats]` — data structure / class definition
- `[stats.h:debug_session_stats]` — data structure / class definition
- `[stats.h:debug_share_stats]` — data structure / class definition
- `[stats.h:cifs_global_stats_fetch]` — public declaration
- `[stats.h:cifs_fs_stats_fetch]` — public declaration
- `[stats.h:cifs_refresh_global_stats]` — public declaration
- `[stats.h:cifs_refresh_fs_stats]` — public declaration
- `[stats.h:cifs_debug_stats_fetch]` — public declaration
- `[stats.h:cifs_debug_server_stats_fetch]` — public declaration
- `[stats.h:cifs_refresh_debug_server_stats]` — public declaration
- `[stats.h:cifs_debug_session_stats_fetch]` — public declaration
- `[stats.h:cifs_refresh_debug_session_stats]` — public declaration
- `[stats.h:cifs_debug_share_stats_fetch]` — public declaration

## Invariants

- `[pmda.c:PM_ERR_INST]` — PCP error boundary check
- `[pmda.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant
- `[stats.c:PM_ERR_APPVERSION]` — PCP error boundary check

## Side Effects

- `[pmda.c:pmdaDSO]` — registers PMDA with PMCD and processes metric fetch/instance PDUs
- `[pmda.c:fopen]` — performs local filesystem or procfs/sysfs I/O
- `[pmda.c:system]` — spawns external child processes
- `[stats.c:fopen]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

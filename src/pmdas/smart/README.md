# smart

## Overview

Performance Metrics Domain Agent (PMDA) for `smart`, collecting and exporting `smart` subsystem metrics to `pmcd` (`pmdasmart.h, smart_stats.h, pmda.c, smart_stats.c`).

## Interface

- `[pmdasmart.h:block_dev]` — data structure / class definition
- `[pmdasmart.h:INDOM]` — macro / constant definition
- `[pmdasmart.h:smart_indom]` — public declaration
- `[pmdasmart.h:metrictable_size]` — public declaration
- `[pmdasmart.h:metrictable]` — `pmdaMetric` descriptor table
- `[smart_stats.h:device_info]` — data structure / class definition
- `[smart_stats.h:nvme_device_info]` — data structure / class definition
- `[smart_stats.h:smart_data]` — data structure / class definition
- `[smart_stats.h:nvme_smart_data]` — data structure / class definition
- `[smart_stats.h:nvme_power_states]` — data structure / class definition
- `[smart_stats.h:nvme_error_log]` — data structure / class definition
- `[smart_stats.h:smart_device_info_fetch]` — public declaration
- `[smart_stats.h:smart_refresh_device_info]` — public declaration
- `[smart_stats.h:smart_data_fetch]` — public declaration
- `[smart_stats.h:smart_refresh_data]` — public declaration
- `[smart_stats.h:nvme_device_info_fetch]` — public declaration
- `[smart_stats.h:nvme_device_refresh_data]` — public declaration
- `[smart_stats.h:nvme_smart_data_fetch]` — public declaration
- `[smart_stats.h:nvme_smart_refresh_data]` — public declaration
- `[smart_stats.h:nvme_power_data_fetch]` — public declaration

## Invariants

- `[pmda.c:PM_ERR_INST]` — PCP error boundary check
- `[pmda.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant
- `[smart_stats.c:PM_ERR_PMID]` — PCP error boundary check

## Side Effects

- `[pmda.c:pmdaDSO]` — registers PMDA with PMCD and processes metric fetch/instance PDUs
- `[pmda.c:readdir]` — performs local filesystem or procfs/sysfs I/O
- `[pmda.c:popen]` — spawns external child processes
- `[smart_stats.c:open]` — performs local filesystem or procfs/sysfs I/O
- `[smart_stats.c:popen]` — spawns external child processes

## Verification

- Run: `cd qa && ./check`

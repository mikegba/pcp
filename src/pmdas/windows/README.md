# windows

## Overview

Performance Metrics Domain Agent (PMDA) for `windows`, collecting and exporting `windows` subsystem metrics to `pmcd` (`hal_mock.h, hypnotoad.h, indom_registry.h, nonblocking_guard.h`).

## Interface

- `[hal_mock.h:hal_mode_t]` — typedef structure/enum
- `[hal_mock.h:hal_hypervisor_t]` — typedef structure/enum
- `[hal_mock.h:hal_config_t]` — typedef structure/enum
- `[hal_mock.h:hal_cpu_package_t]` — typedef structure/enum
- `[hal_mock.h:HAL_THROTTLE_NONE]` — macro / constant definition
- `[hal_mock.h:HAL_THROTTLE_THERMAL]` — macro / constant definition
- `[hal_mock.h:HAL_THROTTLE_POWER_LIMIT]` — macro / constant definition
- `[hal_mock.h:HAL_THROTTLE_CURRENT_LIMIT]` — macro / constant definition
- `[hal_mock.h:HAL_THROTTLE_CROSS_DOMAIN]` — macro / constant definition
- `[hal_mock.h:hal_init]` — public declaration
- `[hal_mock.h:hal_shutdown]` — public declaration
- `[hal_mock.h:hal_get_mode]` — public declaration
- `[hal_mock.h:hal_get_mode_name]` — public declaration
- `[hal_mock.h:hal_is_virtualized]` — public declaration
- `[hal_mock.h:hal_get_hypervisor]` — public declaration
- `[hypnotoad.h:pdh_valueflags_t]` — typedef structure/enum
- `[hypnotoad.h:pdh_value_t]` — typedef structure/enum
- `[hypnotoad.h:pdh_metricflag_t]` — typedef structure/enum
- `[hypnotoad.h:pdh_metric_t]` — typedef structure/enum
- `[hypnotoad.h:MAX_M_PATH_LEN]` — macro / constant definition

## Invariants

- `[hal.c:PM_ERR_VALUE]` — PCP error boundary check
- `[helptext.c:PM_ERR_PMID]` — PCP error boundary check
- `[pmda.c:PM_ERR_PMID]` — PCP error boundary check
- `[pmda.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant
- `[workloads_win.c:PM_ERR_AGAIN]` — PCP error boundary check

## Side Effects

- `[nonblocking_guard.h:open]` — performs local filesystem or procfs/sysfs I/O
- `[error.c:connect]` — performs network / IPC socket I/O
- `[error.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[error.c:system]` — spawns external child processes
- `[hardware_win.c:socket]` — performs network / IPC socket I/O
- `[pdhmatch.sh:rm]` — creates, rotates, or removes filesystem logs/archives/configs
- `[pmda.c:pmdaDSO]` — registers PMDA with PMCD and processes metric fetch/instance PDUs
- `[pmda.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[pmda.c:system]` — spawns external child processes

## Verification

- Run: `cd qa && ./check`

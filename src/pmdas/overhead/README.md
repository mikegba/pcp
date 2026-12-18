# overhead

## Overview

Performance Metrics Domain Agent (PMDA) for `overhead`, collecting and exporting `overhead` subsystem metrics to `pmcd` (`overhead.h, overhead.c, config.c, pmda.c`).

## Interface

- `[overhead.h:prior]` — typedef structure/enum
- `[overhead.h:grouptab_t]` — typedef structure/enum
- `[overhead.h:P_INIT]` — macro / constant definition
- `[overhead.h:P_DATA]` — macro / constant definition
- `[overhead.h:P_SEEN]` — macro / constant definition
- `[overhead.h:P_GONE]` — macro / constant definition
- `[overhead.c:overhead_init]` — public function
- `[config.c:do_config]` — public function
- `[pmda.c:usage]` — public function
- `[pmda.c:main]` — CLI entry point
- `[refresh.c:pidtab_t]` — typedef structure/enum
- `[refresh.c:refresh]` — public function

## Invariants

- `[overhead.c:pthread_mutex_lock]` — thread-safety synchronization invariant
- `[overhead.c:assert]` — runtime assertion invariant
- `[overhead.c:PM_ERR_PMID]` — PCP error boundary check
- `[overhead.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant
- `[pmda.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant
- `[refresh.c:pthread_mutex_lock]` — thread-safety synchronization invariant

## Side Effects

- `[overhead.c:system]` — spawns external child processes
- `[config.c:fopen]` — performs local filesystem or procfs/sysfs I/O
- `[pmda.c:pmdaDaemon]` — registers PMDA with PMCD and processes metric fetch/instance PDUs
- `[pmda.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[refresh.c:open]` — performs local filesystem or procfs/sysfs I/O
- `[refresh.c:signal]` — installs process signal handlers

## Verification

- Run: `cd qa && ./check`

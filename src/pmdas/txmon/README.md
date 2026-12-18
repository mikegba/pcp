# txmon

## Overview

Performance Metrics Domain Agent (PMDA) for `txmon`, collecting and exporting `txmon` subsystem metrics to `pmcd` (`txmon.h, txmon.c, txrecord.c`).

## Interface

- `[txmon.h:control_t]` — typedef structure/enum
- `[txmon.h:stat_t]` — typedef structure/enum
- `[txmon.h:MAXNAMESIZE]` — macro / constant definition
- `[txmon.h:KEY]` — macro / constant definition
- `[txmon.h:IPC_CREAT]` — macro / constant definition
- `[txmon.h:IPC_RMID]` — macro / constant definition
- `[txmon.h:shmget]` — public declaration
- `[txmon.h:shmat]` — public declaration
- `[txmon.h:shmctl]` — public declaration
- `[txmon.c:txmon_init]` — public function
- `[txmon.c:main]` — CLI entry point
- `[txmon.c:indomtab]` — `pmdaIndom` descriptor table
- `[txmon.c:metrictab]` — `pmdaMetric` descriptor table
- `[txmon.c:longopts]` — `pmLongOptions` descriptor table
- `[txrecord.c:main]` — CLI entry point

## Invariants

- `[txmon.c:PM_ERR_INST]` — PCP error boundary check
- `[txmon.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant

## Side Effects

- `[txmon.h:write]` — performs local filesystem or procfs/sysfs I/O
- `[txmon.h:shmget]` — maps or mutates shared memory segments
- `[txmon.c:pmdaDaemon]` — registers PMDA with PMCD and processes metric fetch/instance PDUs
- `[txmon.c:shmget]` — maps or mutates shared memory segments
- `[txrecord.c:shmget]` — maps or mutates shared memory segments

## Verification

- Run: `cd qa && ./check`

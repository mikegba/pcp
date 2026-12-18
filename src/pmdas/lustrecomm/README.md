# lustrecomm

## Overview

Performance Metrics Domain Agent (PMDA) for `lustrecomm`, collecting and exporting `lustrecomm` subsystem metrics to `pmcd` (`libreadfiles.h, lustrecomm.c, file_indexed.c, file_single.c`).

## Interface

- `[libreadfiles.h:file_state]` — data structure / class definition
- `[libreadfiles.h:BUFFERBLOCK]` — macro / constant definition
- `[libreadfiles.h:timespec_add]` — public declaration
- `[libreadfiles.h:timespec_le]` — public declaration
- `[libreadfiles.h:refresh_file]` — public declaration
- `[libreadfiles.h:file_indexed]` — public declaration
- `[libreadfiles.h:file_single]` — public declaration
- `[lustrecomm.c:lustrecomm_init]` — public function
- `[lustrecomm.c:main]` — CLI entry point
- `[lustrecomm.c:metrictab]` — `pmdaMetric` descriptor table
- `[lustrecomm.c:longopts]` — `pmLongOptions` descriptor table
- `[file_indexed.c:file_indexed]` — public function
- `[file_single.c:file_single]` — public function
- `[refresh_file.c:refresh_file]` — public function
- `[timespec_routines.c:timespec_add]` — public function
- `[timespec_routines.c:timespec_le]` — public function

## Invariants

- `[lustrecomm.c:PM_ERR_PMID]` — PCP error boundary check
- `[lustrecomm.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant

## Side Effects

- `[libreadfiles.h:write]` — performs local filesystem or procfs/sysfs I/O
- `[lustrecomm.c:pmdaDSO]` — registers PMDA with PMCD and processes metric fetch/instance PDUs
- `[file_indexed.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[file_single.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[file_single.c:system]` — spawns external child processes
- `[refresh_file.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[timespec_routines.c:write]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

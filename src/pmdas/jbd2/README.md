# jbd2

## Overview

Performance Metrics Domain Agent (PMDA) for `jbd2`, collecting and exporting `jbd2` subsystem metrics to `pmcd` (`convert.h, proc_jbd2.h, pmda.c, proc_jbd2.c`).

## Interface

- `[convert.h:KERNEL_ULONG]` — macro / constant definition
- `[proc_jbd2.h:proc_jbd2_t]` — typedef structure/enum
- `[proc_jbd2.h:refresh_jbd2]` — public declaration
- `[pmda.c:jbd2_init]` — public function
- `[pmda.c:main]` — CLI entry point
- `[pmda.c:indomtab]` — `pmdaIndom` descriptor table
- `[pmda.c:metrictab]` — `pmdaMetric` descriptor table
- `[pmda.c:longopts]` — `pmLongOptions` descriptor table
- `[proc_jbd2.c:refresh_jbd2]` — public function

## Invariants

- `[pmda.c:PM_ERR_INST]` — PCP error boundary check
- `[pmda.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant

## Side Effects

- `[pmda.c:pmdaDSO]` — registers PMDA with PMCD and processes metric fetch/instance PDUs
- `[proc_jbd2.c:fopen]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

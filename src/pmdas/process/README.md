# process

## Overview

Performance Metrics Domain Agent (PMDA) for `process`, collecting and exporting `process` subsystem metrics to `pmcd` (`process.c`).

## Interface

- `[process.c:process_refresh_pidlist]` — public function
- `[process.c:process_init]` — public function
- `[process.c:main]` — CLI entry point
- `[process.c:indomtab]` — `pmdaIndom` descriptor table
- `[process.c:metrictab]` — `pmdaMetric` descriptor table
- `[process.c:longopts]` — `pmLongOptions` descriptor table

## Invariants

- `[process.c:PM_ERR_PMID]` — PCP error boundary check
- `[process.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant

## Side Effects

- `[process.c:pmdaDSO]` — registers PMDA with PMCD and processes metric fetch/instance PDUs
- `[process.c:fopen]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

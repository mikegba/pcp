# denki

## Overview

Performance Metrics Domain Agent (PMDA) for `denki`, collecting and exporting `denki` subsystem metrics to `pmcd` (`denki.c`).

## Interface

- `[denki.c:lookup_rapl_dom]` — public function
- `[denki.c:denki_init]` — public function
- `[denki.c:main]` — CLI entry point
- `[denki.c:indomtab]` — `pmdaIndom` descriptor table
- `[denki.c:metrictab]` — `pmdaMetric` descriptor table
- `[denki.c:longopts]` — `pmLongOptions` descriptor table

## Invariants

- `[denki.c:PM_ERR_INST]` — PCP error boundary check
- `[denki.c:pmdaInit]` — PMDA domain and interface version negotiation invariant

## Side Effects

- `[denki.c:pmdaDSO]` — registers PMDA with PMCD and processes metric fetch/instance PDUs
- `[denki.c:pmFetch]` — queries or mutates PCP metric context over PMAPI
- `[denki.c:fopen]` — performs local filesystem or procfs/sysfs I/O
- `[denki.c:system]` — spawns external child processes

## Verification

- Run: `cd qa && ./check`

# mounts

## Overview

Performance Metrics Domain Agent (PMDA) for `mounts`, collecting and exporting `mounts` subsystem metrics to `pmcd` (`mounts.c`).

## Interface

- `[mounts.c:mountinfo]` — typedef structure/enum
- `[mounts.c:mounts_init]` — public function
- `[mounts.c:main]` — CLI entry point
- `[mounts.c:indomtab]` — `pmdaIndom` descriptor table
- `[mounts.c:metrictab]` — `pmdaMetric` descriptor table
- `[mounts.c:longopts]` — `pmLongOptions` descriptor table

## Invariants

- `[mounts.c:PM_ERR_PMID]` — PCP error boundary check
- `[mounts.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant

## Side Effects

- `[mounts.c:pmdaDSO]` — registers PMDA with PMCD and processes metric fetch/instance PDUs
- `[mounts.c:fopen]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

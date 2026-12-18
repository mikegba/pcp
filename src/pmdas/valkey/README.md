# valkey

## Overview

Performance Metrics Domain Agent (PMDA) for `valkey`, collecting and exporting `valkey` subsystem metrics to `pmcd` (`pmdavalkey.c`).

## Interface

- `[pmdavalkey.c:keyspace_data_t]` — typedef structure/enum
- `[pmdavalkey.c:errorstats_data_t]` — typedef structure/enum
- `[pmdavalkey.c:modules_data_t]` — typedef structure/enum
- `[pmdavalkey.c:valkey_init]` — public function
- `[pmdavalkey.c:main]` — CLI entry point
- `[pmdavalkey.c:indomtab]` — `pmdaIndom` descriptor table
- `[pmdavalkey.c:metrictab]` — `pmdaMetric` descriptor table
- `[pmdavalkey.c:longopts]` — `pmLongOptions` descriptor table

## Invariants

- `[pmdavalkey.c:PM_ERR_INST]` — PCP error boundary check
- `[pmdavalkey.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant

## Side Effects

- `[pmdavalkey.c:pmdaDSO]` — registers PMDA with PMCD and processes metric fetch/instance PDUs
- `[pmdavalkey.c:fopen]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

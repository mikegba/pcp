# kvm

## Overview

Performance Metrics Domain Agent (PMDA) for `kvm`, collecting and exporting `kvm` subsystem metrics to `pmcd` (`kvmstat.h, kvmstat.c`).

## Interface

- `[kvmstat.c:kvm_debug_value_t]` — typedef structure/enum
- `[kvmstat.c:kvm_trace_value_t]` — typedef structure/enum
- `[kvmstat.c:kvm_init]` — public function
- `[kvmstat.c:main]` — CLI entry point
- `[kvmstat.c:indomtab]` — `pmdaIndom` descriptor table
- `[kvmstat.c:longopts]` — `pmLongOptions` descriptor table
- `[kvmstat.c:metrictab]` — `pmdaMetric` descriptor table
- `[kvmstat.c:transferred]` — `pmdaMetric` descriptor table

## Invariants

- `[kvmstat.c:PM_ERR_PERMISSION]` — PCP error boundary check
- `[kvmstat.c:pmdaInit]` — PMDA domain and interface version negotiation invariant

## Side Effects

- `[kvmstat.c:pmdaDSO]` — registers PMDA with PMCD and processes metric fetch/instance PDUs
- `[kvmstat.c:readdir]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

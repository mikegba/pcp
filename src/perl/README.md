# perl

## Overview

Intermediate blueprint grouping `src/perl` subdirectories (PMDA) within Performance Co-Pilot.

## Subdirectories & Boundaries

- `PMDA`: [`./PMDA/README.md`](./PMDA/README.md) - Perl XS bindings (`PCP::PMDA`) and C helper routines (`local.c`, `cvalue.c`, `local.h`) for authoring Performance Metrics Domain Agents in Perl.

## Interface

- From `./PMDA/`: `[local.h:timers_t]` — typedef structure/enum
- From `./PMDA/`: `[local.h:file_type_t]` — typedef structure/enum
- From `./PMDA/`: `[local.h:pipe_data_t]` — typedef structure/enum

## Invariants

- From `./PMDA/`: `[local.h:pmdaInterface]` — PMDA domain and interface version negotiation invariant
- From `./PMDA/`: `[cvalue.c:PM_ERR_GENERIC]` — PCP error boundary check

## Side Effects

- From `./PMDA/`: `[local.c:open]` — performs local filesystem or procfs/sysfs I/O
- From `./PMDA/`: `[local.c:signal]` — installs process signal handlers

## Verification

- Run: `cd qa && ./check`

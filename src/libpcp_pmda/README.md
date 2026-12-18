# libpcp_pmda

## Overview

Intermediate blueprint grouping `src/libpcp_pmda` subdirectories (src) within Performance Co-Pilot.

## Subdirectories & Boundaries

- `src`: [`./src/README.md`](./src/README.md) - Core implementation module (`src/libpcp_pmda/src`) for `libpcp_pmda`, providing PCP library routines (`libdefs.h, queues.h, cache.c, callback.c`).

## Interface

- From `./src/`: `[libdefs.h:e_ext_t]` — typedef structure/enum
- From `./src/`: `[libdefs.h:HAVE_V_TWO]` — macro / constant definition
- From `./src/`: `[libdefs.h:HAVE_V_FOUR]` — macro / constant definition

## Invariants

- From `./src/`: `[libdefs.h:pmdaInterface]` — PMDA domain and interface version negotiation invariant
- From `./src/`: `[cache.c:PM_ERR_GENERIC]` — PCP error boundary check

## Side Effects

- From `./src/`: `[libdefs.h:pmdaDSO]` — registers PMDA with PMCD and processes metric fetch/instance PDUs
- From `./src/`: `[cache.c:mkdir]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

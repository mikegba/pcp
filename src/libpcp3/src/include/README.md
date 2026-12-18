# include

## Overview

Intermediate blueprint grouping `src/libpcp3/src/include` subdirectories (pcp) within Performance Co-Pilot.

## Subdirectories & Boundaries

- `pcp`: [`./pcp/README.md`](./pcp/README.md) - Core implementation module (`src/libpcp3/src/include/pcp`) for `libpcp3`, providing PCP library routines (`config32.h, config64.h, deprecated.h, fault.h`).

## Interface

- From `./pcp/`: `[config32.h:HAVE_32BIT_LONG]` — macro / constant definition
- From `./pcp/`: `[config32.h:HAVE_32BIT_PTR]` — macro / constant definition
- From `./pcp/`: `[config32.h:PM_PAD_RESULT]` — macro / constant definition

## Invariants

- From `./pcp/`: `[deprecated.h:__pmSetProcessIdentity]` — process privilege / identity invariant
- From `./pcp/`: `[libpcp.h:PM_LOCK]` — thread-safety synchronization invariant

## Side Effects

- From `./pcp/`: `[libpcp.h:pmFetch]` — queries or mutates PCP metric context over PMAPI
- From `./pcp/`: `[libpcp.h:connect]` — performs network / IPC socket I/O

## Verification

- Run: `cd qa && ./check`

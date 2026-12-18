# libpcp3

## Overview

Intermediate blueprint grouping `src/libpcp3` subdirectories (src) within Performance Co-Pilot.

## Subdirectories & Boundaries

- `src`: [`./src/README.md`](./src/README.md) - Core implementation module (`src/libpcp3/src`) for `libpcp3`, providing PCP library routines (`compiler.h, derive.h, internal.h, sha256.h`).

## Interface

- From `./src/`: `[compiler.h:_PCP_HIDDEN]` — macro / constant definition
- From `./src/`: `[derive.h:val_t]` — typedef structure/enum
- From `./src/`: `[derive.h:info_t]` — typedef structure/enum

## Invariants

- From `./src/`: `[internal.h:assert]` — runtime assertion invariant
- From `./src/`: `[internal.h:getopt]` — CLI option validation invariant

## Side Effects

- From `./src/`: `[derive.h:pmFetch]` — queries or mutates PCP metric context over PMAPI
- From `./src/`: `[derive.h:bind]` — performs network / IPC socket I/O

## Verification

- Run: `cd qa && ./check`

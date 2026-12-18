# libpcp_archive

## Overview

Intermediate blueprint grouping `src/libpcp_archive` subdirectories (src) within Performance Co-Pilot.

## Subdirectories & Boundaries

- `src`: [`./src/README.md`](./src/README.md) - Core implementation module (`src/libpcp_archive/src`) for `libpcp_archive`, providing PCP library routines (`indom.c, io.c`).

## Interface

- From `./src/`: `[indom.c:indom_ctl]` — typedef structure/enum
- From `./src/`: `[indom.c:pmaSortInDom]` — public function
- From `./src/`: `[indom.c:pmaSameInDom]` — public function

## Invariants

- From `./src/`: `[io.c:assert]` — runtime assertion invariant
- From `./src/`: `[io.c:PM_ERR_EOL]` — PCP error boundary check

## Side Effects

- From `./src/`: `[indom.c:pmNewContext]` — queries or mutates PCP metric context over PMAPI
- From `./src/`: `[io.c:write]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

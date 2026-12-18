# libpcp_gui

## Overview

Intermediate blueprint grouping `src/libpcp_gui` subdirectories (src) within Performance Co-Pilot.

## Subdirectories & Boundaries

- `src`: [`./src/README.md`](./src/README.md) - Core implementation module (`src/libpcp_gui/src`) for `libpcp_gui`, providing PCP library routines (`record.c, timeclient.c, timestate.c`).

## Interface

- From `./src/`: `[record.c:record_t]` — typedef structure/enum
- From `./src/`: `[record.c:pmRecordSetup]` — public function
- From `./src/`: `[record.c:pmRecordAddHost]` — public function

## Invariants

- From `./src/`: `[record.c:PM_ERR_IPC]` — PCP error boundary check
- From `./src/`: `[timeclient.c:PM_ERR_IPC]` — PCP error boundary check

## Side Effects

- From `./src/`: `[record.c:unlink]` — performs local filesystem or procfs/sysfs I/O
- From `./src/`: `[record.c:fork]` — spawns external child processes

## Verification

- Run: `cd qa && ./check`

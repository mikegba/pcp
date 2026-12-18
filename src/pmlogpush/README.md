# pmlogpush

## Overview

PCP archive management and maintenance utility (`pmlogpush`) operating on `pmlogger` archive volumes (`pmlogpush.c`).

## Interface

- `[pmlogpush.c:main]` — CLI entry point
- `[pmlogpush.c:longopts]` — `pmLongOptions` descriptor table
- `[pmlogpush.c:opts]` — `pmOptions` descriptor table

## Invariants

- `[pmlogpush.c:PM_UNLOCK]` — thread-safety synchronization invariant
- `[pmlogpush.c:pmGetOptions]` — CLI option validation invariant

## Side Effects

- `[pmlogpush.c:pmNewContext]` — queries or mutates PCP metric context over PMAPI
- `[pmlogpush.c:socket]` — performs network / IPC socket I/O
- `[pmlogpush.c:fopen]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

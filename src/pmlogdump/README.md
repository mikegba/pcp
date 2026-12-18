# pmlogdump

## Overview

PCP archive management and maintenance utility (`pmlogdump`) operating on `pmlogger` archive volumes (`pmlogdump.c`).

## Interface

- `[pmlogdump.c:sort_indom]` — typedef structure/enum
- `[pmlogdump.c:main]` — CLI entry point
- `[pmlogdump.c:longopts]` — `pmLongOptions` descriptor table
- `[pmlogdump.c:opts]` — `pmOptions` descriptor table

## Invariants

- `[pmlogdump.c:PM_UNLOCK]` — thread-safety synchronization invariant
- `[pmlogdump.c:pmGetOptions]` — CLI option validation invariant
- `[pmlogdump.c:PM_ERR_FEATURE]` — PCP error boundary check

## Side Effects

- `[pmlogdump.c:pmLookupName]` — queries or mutates PCP metric context over PMAPI
- `[pmlogdump.c:fopen]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

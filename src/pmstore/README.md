# pmstore

## Overview

Performance Co-Pilot daemon/client component (`pmstore`) implemented in `pmstore.c`.

## Interface

- `[pmstore.c:main]` — CLI entry point
- `[pmstore.c:longopts]` — `pmLongOptions` descriptor table
- `[pmstore.c:opts]` — `pmOptions` descriptor table

## Invariants

- `[pmstore.c:pmGetOptions]` — CLI option validation invariant
- `[pmstore.c:PM_ERR_TYPE]` — PCP error boundary check

## Side Effects

- `[pmstore.c:pmFetch]` — queries or mutates PCP metric context over PMAPI
- `[pmstore.c:connect]` — performs network / IPC socket I/O

## Verification

- Run: `cd qa && ./check`

# pmcd_wait

## Overview

Performance Co-Pilot daemon/client component (`pmcd_wait`) implemented in `pmcd_wait.c`.

## Interface

- `[pmcd_wait.c:PrintTimeout]` — public function
- `[pmcd_wait.c:main]` — CLI entry point
- `[pmcd_wait.c:longopts]` — `pmLongOptions` descriptor table
- `[pmcd_wait.c:opts]` — `pmOptions` descriptor table

## Invariants

- `[pmcd_wait.c:pmGetOptions]` — CLI option validation invariant
- `[pmcd_wait.c:PM_ERR_IPC]` — PCP error boundary check

## Side Effects

- `[pmcd_wait.c:pmNewContext]` — queries or mutates PCP metric context over PMAPI
- `[pmcd_wait.c:connect]` — performs network / IPC socket I/O

## Verification

- Run: `cd qa && ./check`

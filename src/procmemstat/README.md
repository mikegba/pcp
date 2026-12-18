# procmemstat

## Overview

PCP component `src/procmemstat`: procmemstat - sample, simple PMAPI client to report your own memory (`procmemstat.c`).

## Interface

- `[procmemstat.c:main]` — CLI entry point
- `[procmemstat.c:longopts]` — `pmLongOptions` descriptor table
- `[procmemstat.c:opts]` — `pmOptions` descriptor table

## Invariants

- `[procmemstat.c:pmGetOptions]` — CLI option validation invariant

## Side Effects

- `[procmemstat.c:pmLookupName]` — queries or mutates PCP metric context over PMAPI
- `[procmemstat.c:connect]` — performs network / IPC socket I/O

## Verification

- Run: `cd qa && ./check`

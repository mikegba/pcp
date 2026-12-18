# pmprobe

## Overview

Performance Co-Pilot daemon/client component (`pmprobe`) implemented in `pmprobe.c`.

## Interface

- `[pmprobe.c:main]` — CLI entry point
- `[pmprobe.c:longopts]` — `pmLongOptions` descriptor table
- `[pmprobe.c:opts]` — `pmOptions` descriptor table

## Invariants

- `[pmprobe.c:assert]` — runtime assertion invariant
- `[pmprobe.c:pmGetOptions]` — CLI option validation invariant

## Side Effects

- `[pmprobe.c:pmFetch]` — queries or mutates PCP metric context over PMAPI
- `[pmprobe.c:connect]` — performs network / IPC socket I/O
- `[pmprobe.c:open]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

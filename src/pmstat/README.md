# pmstat

## Overview

Performance Co-Pilot daemon/client component (`pmstat`) implemented in `pmstat.c`.

## Interface

- `[pmstat.c:statsrc]` — data structure / class definition
- `[pmstat.c:main]` — CLI entry point
- `[pmstat.c:longopts]` — `pmLongOptions` descriptor table
- `[pmstat.c:opts]` — `pmOptions` descriptor table

## Invariants

- `[pmstat.c:pmGetOptions]` — CLI option validation invariant
- `[pmstat.c:PM_ERR_IPC]` — PCP error boundary check

## Side Effects

- `[pmstat.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[pmstat.c:system]` — spawns external child processes
- `[pmstat.c:__pmSetSignalHandler]` — installs process signal handlers

## Verification

- Run: `cd qa && ./check`

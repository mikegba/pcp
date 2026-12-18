# pmpost

## Overview

Performance Co-Pilot daemon/client component (`pmpost`) implemented in `pmpost.c`.

## Interface

- `[pmpost.c:main]` — CLI entry point
- `[pmpost.c:longopts]` — `pmLongOptions` descriptor table
- `[pmpost.c:opts]` — `pmOptions` descriptor table

## Invariants

- `[pmpost.c:pmGetOptions]` — CLI option validation invariant
- `[pmpost.c:geteuid]` — process privilege / identity invariant

## Side Effects

- `[pmpost.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[pmpost.c:system]` — spawns external child processes

## Verification

- Run: `cd qa && ./check`

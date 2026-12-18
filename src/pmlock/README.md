# pmlock

## Overview

Performance Co-Pilot daemon/client component (`pmlock`) implemented in `pmlock.c`.

## Interface

- `[pmlock.c:main]` — CLI entry point
- `[pmlock.c:longopts]` — `pmLongOptions` descriptor table
- `[pmlock.c:opts]` — `pmOptions` descriptor table

## Invariants

- `[pmlock.c:pmgetopt_r]` — CLI option validation invariant

## Side Effects

- `[pmlock.c:write]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

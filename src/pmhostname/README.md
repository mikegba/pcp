# pmhostname

## Overview

Performance Co-Pilot daemon/client component (`pmhostname`) implemented in `pmhostname.c`.

## Interface

- `[pmhostname.c:main]` — CLI entry point
- `[pmhostname.c:longopts]` — `pmLongOptions` descriptor table
- `[pmhostname.c:opts]` — `pmOptions` descriptor table

## Invariants

- `[pmhostname.c:pmGetOptions]` — CLI option validation invariant

## Side Effects

- None

## Verification

- Run: `cd qa && ./check`

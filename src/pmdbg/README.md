# pmdbg

## Overview

Performance Co-Pilot daemon/client component (`pmdbg`) implemented in `pmdbg.c`.

## Interface

- `[pmdbg.c:main]` — CLI entry point
- `[pmdbg.c:longopts]` — `pmLongOptions` descriptor table
- `[pmdbg.c:opts]` — `pmOptions` descriptor table

## Invariants

- `[pmdbg.c:pmgetopt_r]` — CLI option validation invariant

## Side Effects

- None

## Verification

- Run: `cd qa && ./check`

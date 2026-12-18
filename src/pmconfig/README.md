# pmconfig

## Overview

Performance Co-Pilot daemon/client component (`pmconfig`) implemented in `pmconfig.c`.

## Interface

- `[pmconfig.c:main]` — CLI entry point
- `[pmconfig.c:longopts]` — `pmLongOptions` descriptor table
- `[pmconfig.c:opts]` — `pmOptions` descriptor table

## Invariants

- `[pmconfig.c:pmgetopt_r]` — CLI option validation invariant

## Side Effects

- None

## Verification

- Run: `cd qa && ./check`

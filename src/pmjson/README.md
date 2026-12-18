# pmjson

## Overview

Performance Co-Pilot daemon/client component (`pmjson`) implemented in `pmjson.c`.

## Interface

- `[pmjson.c:main]` — CLI entry point
- `[pmjson.c:longopts]` — `pmLongOptions` descriptor table
- `[pmjson.c:opts]` — `pmOptions` descriptor table

## Invariants

- `[pmjson.c:pmGetOptions]` — CLI option validation invariant

## Side Effects

- `[pmjson.c:write]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

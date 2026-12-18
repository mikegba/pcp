# pmdate

## Overview

Performance Co-Pilot daemon/client component (`pmdate`) implemented in `pmdate.c`.

## Interface

- `[pmdate.c:main]` — CLI entry point

## Invariants

- None

## Side Effects

- `[pmdate.c:write]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

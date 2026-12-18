# pmiestatus

## Overview

Performance Co-Pilot daemon/client component (`pmiestatus`) implemented in `pmiestatus.c`.

## Interface

- `[pmiestatus.c:main]` — CLI entry point

## Invariants

- None

## Side Effects

- `[pmiestatus.c:open]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

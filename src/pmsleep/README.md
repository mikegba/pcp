# pmsleep

## Overview

Performance Co-Pilot daemon/client component (`pmsleep`) implemented in `pmsleep.c`.

## Interface

- `[pmsleep.c:main]` — CLI entry point

## Invariants

- None

## Side Effects

- `[pmsleep.c:signal]` — installs process signal handlers

## Verification

- Run: `cd qa && ./check`

# pmpython

## Overview

Performance Co-Pilot daemon/client component (`pmpython`) implemented in `pmpython.c`.

## Interface

- `[pmpython.c:main]` — CLI entry point

## Invariants

- None

## Side Effects

- `[pmpython.c:execute]` — spawns external child processes

## Verification

- Run: `cd qa && ./check`

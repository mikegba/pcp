# pmdumptext

## Overview

Performance Co-Pilot daemon/client component (`pmdumptext`) implemented in `pmdumptext.cpp`.

## Interface

- `[pmdumptext.cpp:main]` — CLI entry point
- `[pmdumptext.cpp:longopts]` — `pmLongOptions` descriptor table
- `[pmdumptext.cpp:opts]` — `pmOptions` descriptor table

## Invariants

- `[pmdumptext.cpp:pmGetOptions]` — CLI option validation invariant

## Side Effects

- `[pmdumptext.cpp:fopen]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

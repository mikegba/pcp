# pmlogpaste

## Overview

PCP archive management and maintenance utility (`pmlogpaste`) operating on `pmlogger` archive volumes (`pmlogpaste.c`).

## Interface

- `[pmlogpaste.c:slurp]` — public function
- `[pmlogpaste.c:pmlogpaste]` — public function
- `[pmlogpaste.c:main]` — CLI entry point
- `[pmlogpaste.c:longopts]` — `pmLongOptions` descriptor table
- `[pmlogpaste.c:opts]` — `pmOptions` descriptor table

## Invariants

- `[pmlogpaste.c:pmGetOptions]` — CLI option validation invariant

## Side Effects

- `[pmlogpaste.c:fopen]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

# pmlogbasename

## Overview

PCP archive management and maintenance utility (`pmlogbasename`) operating on `pmlogger` archive volumes (`pmlogbasename.c`).

## Interface

- `[pmlogbasename.c:main]` — CLI entry point
- `[pmlogbasename.c:longopts]` — `pmLongOptions` descriptor table
- `[pmlogbasename.c:opts]` — `pmOptions` descriptor table

## Invariants

- `[pmlogbasename.c:pmGetOptions]` — CLI option validation invariant

## Side Effects

- None

## Verification

- Run: `cd qa && ./check`

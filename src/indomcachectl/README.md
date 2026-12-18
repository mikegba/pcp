# indomcachectl

## Overview

Instance domain cache management utility (`indomcachectl`) for inspecting and managing persisted PMDA instance domain cache files in `$PCP_VAR_DIR/config/pmda` (`indomcachectl.c`).

## Interface

- `[indomcachectl.c:main]` — CLI entry point
- `[indomcachectl.c:longopts]` — `pmLongOptions` descriptor table
- `[indomcachectl.c:opts]` — `pmOptions` descriptor table

## Invariants

- `[indomcachectl.c:pmGetOptions]` — CLI option validation invariant
- `[indomcachectl.c:geteuid]` — process privilege / identity invariant

## Side Effects

- None

## Verification

- Run: `cd qa && ./check`

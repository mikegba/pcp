# libpcp_mmv

## Overview

Intermediate blueprint grouping `src/libpcp_mmv` subdirectories (src) within Performance Co-Pilot.

## Subdirectories & Boundaries

- `src`: [`./src/README.md`](./src/README.md) - Core implementation module (`src/libpcp_mmv/src`) for `libpcp_mmv`, providing PCP library routines (`mmv_stats.c`).

## Interface

- From `./src/`: `[mmv_stats.c:mmv_registry]` — data structure / class definition
- From `./src/`: `[mmv_stats.c:mmv_stats_init]` — public function
- From `./src/`: `[mmv_stats.c:mmv_stats2_init]` — public function

## Invariants

- None

## Side Effects

- From `./src/`: `[mmv_stats.c:unlink]` — performs local filesystem or procfs/sysfs I/O
- From `./src/`: `[mmv_stats.c:mmv_stats_init]` — maps or mutates shared memory segments

## Verification

- Run: `cd qa && ./check`

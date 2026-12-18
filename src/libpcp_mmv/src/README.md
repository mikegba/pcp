# src

## Overview

Core implementation module (`src/libpcp_mmv/src`) for `libpcp_mmv`, providing PCP library routines (`mmv_stats.c`).

## Interface

- `[mmv_stats.c:mmv_registry]` — data structure / class definition
- `[mmv_stats.c:mmv_stats_init]` — public function
- `[mmv_stats.c:mmv_stats2_init]` — public function
- `[mmv_stats.c:mmv_stats_registry]` — public function
- `[mmv_stats.c:mmv_stats_add_metric]` — public function
- `[mmv_stats.c:mmv_stats_add_indom]` — public function
- `[mmv_stats.c:mmv_stats_add_instance]` — public function
- `[mmv_stats.c:mmv_stats_add_registry_label]` — public function
- `[mmv_stats.c:mmv_stats_add_indom_label]` — public function
- `[mmv_stats.c:mmv_stats_add_metric_label]` — public function
- `[mmv_stats.c:mmv_stats_add_instance_label]` — public function
- `[mmv_stats.c:mmv_stats_start]` — public function
- `[mmv_stats.c:mmv_stats_stop]` — public function
- `[mmv_stats.c:mmv_stats_reset]` — public function
- `[mmv_stats.c:mmv_stats_free]` — public function

## Invariants

- None

## Side Effects

- `[mmv_stats.c:unlink]` — performs local filesystem or procfs/sysfs I/O
- `[mmv_stats.c:mmv_stats_init]` — maps or mutates shared memory segments

## Verification

- Run: `cd qa && ./check`

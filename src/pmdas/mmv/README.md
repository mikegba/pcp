# mmv

## Overview

Performance Metrics Domain Agent (PMDA) for `mmv`, collecting and exporting `mmv` subsystem metrics to `pmcd` (`acme.c, mmvdump.c`).

## Interface

- `[acme.c:main]` — CLI entry point
- `[mmvdump.c:dump_indoms]` — public function
- `[mmvdump.c:dump_insts1]` — public function
- `[mmvdump.c:dump_insts2]` — public function
- `[mmvdump.c:dump_insts]` — public function
- `[mmvdump.c:dump_metrics1]` — public function
- `[mmvdump.c:dump_metrics2]` — public function
- `[mmvdump.c:dump_metrics]` — public function
- `[mmvdump.c:dump_value]` — public function
- `[mmvdump.c:dump_values1]` — public function
- `[mmvdump.c:dump_values2]` — public function
- `[mmvdump.c:dump_values]` — public function
- `[mmvdump.c:dump_strings]` — public function
- `[mmvdump.c:dump_labels]` — public function
- `[mmvdump.c:dump]` — public function
- `[mmvdump.c:main]` — CLI entry point
- `src`: [`./src/README.md`](./src/README.md) - Submodule `src` for the `mmv` PMDA (`mmv.c`).

## Invariants

- None

## Side Effects

- `[acme.c:mmv_stats_init]` — maps or mutates shared memory segments
- `[mmvdump.c:open]` — performs local filesystem or procfs/sysfs I/O
- `[mmvdump.c:mmap]` — maps or mutates shared memory segments

## Verification

- Run: `cd qa && ./check`

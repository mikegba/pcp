# deps

## Overview

Intermediate blueprint grouping `src/libpcp3/src/deps` subdirectories (jsonsl) within Performance Co-Pilot.

## Subdirectories & Boundaries

- `jsonsl`: [`./jsonsl/README.md`](./jsonsl/README.md) - Core implementation module (`src/libpcp3/src/deps/jsonsl`) for `libpcp3`, providing PCP library routines (`jsonsl.h, jsonsl.c`).

## Interface

- From `./jsonsl/`: `[jsonsl.h:jsonsl_state_st]` — data structure / class definition
- From `./jsonsl/`: `[jsonsl.h:jsonsl_st]` — data structure / class definition
- From `./jsonsl/`: `[jsonsl.h:jsonsl_jpr_component_st]` — data structure / class definition

## Invariants

- None

## Side Effects

- From `./jsonsl/`: `[jsonsl.c:write]` — performs local filesystem or procfs/sysfs I/O
- From `./jsonsl/`: `[jsonsl.c:execute]` — spawns external child processes

## Verification

- Run: `cd qa && ./check`

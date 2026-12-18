# jsonsl

## Overview

Core implementation module (`src/libpcp3/src/deps/jsonsl`) for `libpcp3`, providing PCP library routines (`jsonsl.h, jsonsl.c`).

## Interface

- `[jsonsl.h:jsonsl_state_st]` — data structure / class definition
- `[jsonsl.h:jsonsl_st]` — data structure / class definition
- `[jsonsl.h:jsonsl_jpr_component_st]` — data structure / class definition
- `[jsonsl.h:jsonsl_jpr_st]` — data structure / class definition
- `[jsonsl.h:jsonsl_type_t]` — typedef structure/enum
- `[jsonsl.h:jsonsl_special_t]` — typedef structure/enum
- `[jsonsl.h:jsonsl_action_t]` — typedef structure/enum
- `[jsonsl.h:jsonsl_error_t]` — typedef structure/enum
- `[jsonsl.h:jsonsl_jpr_match_t]` — typedef structure/enum
- `[jsonsl.h:jsonsl_jpr_type_t]` — typedef structure/enum
- `[jsonsl.h:JSONSL__NAN_PROXY]` — macro / constant definition
- `[jsonsl.h:JSONSL__INF_PROXY]` — macro / constant definition
- `[jsonsl.h:void]` — public declaration
- `[jsonsl.h:int]` — public declaration
- `[jsonsl.h:jsonsl_new]` — public declaration
- `[jsonsl.c:jsonsl_metrics_st]` — data structure / class definition
- `[jsonsl.c:jsonsl_dump_global_metrics]` — public function
- `[jsonsl.c:jsonsl_new]` — public function
- `[jsonsl.c:jsonsl_reset]` — public function
- `[jsonsl.c:jsonsl_destroy]` — public function

## Invariants

- None

## Side Effects

- `[jsonsl.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[jsonsl.c:execute]` — spawns external child processes
- `[jsonsl.c:signal]` — installs process signal handlers

## Verification

- Run: `cd qa && ./check`

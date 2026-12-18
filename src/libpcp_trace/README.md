# libpcp_trace

## Overview

Intermediate blueprint grouping `src/libpcp_trace` subdirectories (src) within Performance Co-Pilot.

## Subdirectories & Boundaries

- `src`: [`./src/README.md`](./src/README.md) - Core implementation module (`src/libpcp_trace/src`) for `libpcp_trace`, providing PCP library routines (`hash.h, ftrace.c, hash.c, p_ack.c`).

## Interface

- From `./src/`: `[hash.h:__pmHashEl]` — data structure / class definition
- From `./src/`: `[hash.h:__pmHashTab]` — data structure / class definition
- From `./src/`: `[hash.h:PM_HASH_SHFT]` — macro / constant definition

## Invariants

- From `./src/`: `[trace.c:pthread_mutex_lock]` — thread-safety synchronization invariant

## Side Effects

- From `./src/`: `[pdu.c:write]` — performs local filesystem or procfs/sysfs I/O
- From `./src/`: `[pdu.c:signal]` — installs process signal handlers

## Verification

- Run: `cd qa && ./check`

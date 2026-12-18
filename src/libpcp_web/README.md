# libpcp_web

## Overview

Intermediate blueprint grouping `src/libpcp_web` subdirectories (src) within Performance Co-Pilot.

## Subdirectories & Boundaries

- `src`: [`./src/README.md`](./src/README.md) - Core implementation module (`src/libpcp_web/src`) for `libpcp_web`, providing PCP library routines (`batons.h, discover.h, encoding.h, http_client.h`).

## Interface

- From `./src/`: `[batons.h:series_baton_magic]` — typedef structure/enum
- From `./src/`: `[batons.h:seriesBatonMagic]` — typedef structure/enum
- From `./src/`: `[batons.h:seriesBatonPhase]` — typedef structure/enum

## Invariants

- From `./src/`: `[batons.c:assert]` — runtime assertion invariant
- From `./src/`: `[discover.c:PM_UNLOCK]` — thread-safety synchronization invariant

## Side Effects

- From `./src/`: `[slots.h:connect]` — performs network / IPC socket I/O
- From `./src/`: `[discover.c:pmNewContext]` — queries or mutates PCP metric context over PMAPI

## Verification

- Run: `cd qa && ./check`

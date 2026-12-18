# libpcp_qmc

## Overview

Intermediate blueprint grouping `src/libpcp_qmc` subdirectories (src) within Performance Co-Pilot.

## Subdirectories & Boundaries

- `src`: [`./src/README.md`](./src/README.md) - Core implementation module (`src/libpcp_qmc/src`) for `libpcp_qmc`, providing PCP library routines (`qmc.h, qmc_config.h, qmc_context.h, qmc_desc.h`).

## Interface

- From `./src/`: `[qmc_context.h:QmcContext]` — data structure / class definition
- From `./src/`: `[qmc_desc.h:QmcDesc]` — data structure / class definition
- From `./src/`: `[qmc_group.h:QmcGroup]` — data structure / class definition

## Invariants

- From `./src/`: `[qmc_context.cpp:Q_ASSERT]` — runtime assertion invariant
- From `./src/`: `[qmc_context.cpp:PM_ERR_IPC]` — PCP error boundary check

## Side Effects

- From `./src/`: `[qmc_context.cpp:pmLookupName]` — queries or mutates PCP metric context over PMAPI
- From `./src/`: `[qmc_group.cpp:pmNewContext]` — queries or mutates PCP metric context over PMAPI

## Verification

- Run: `cd qa && ./check`

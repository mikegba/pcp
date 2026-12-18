# libpcp_pmcd

## Overview

Intermediate blueprint grouping `src/libpcp_pmcd` subdirectories (src) within Performance Co-Pilot.

## Subdirectories & Boundaries

- `src`: [`./src/README.md`](./src/README.md) - Core implementation module (`src/libpcp_pmcd/src`) for `libpcp_pmcd`, providing PCP library routines (`client.c, data.c, trace.c`).

## Interface

- From `./src/`: `[client.c:GetClient]` — public function
- From `./src/`: `[client.c:SetClientAttribute]` — public function
- From `./src/`: `[client.c:ShowClients]` — public function

## Invariants

- None

## Side Effects

- From `./src/`: `[data.c:pmFetch]` — queries or mutates PCP metric context over PMAPI
- From `./src/`: `[data.c:open]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

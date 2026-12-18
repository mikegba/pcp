# pmcd

## Overview

Intermediate blueprint grouping `src/pmdas/pmcd` subdirectories (src) within Performance Co-Pilot.

## Subdirectories & Boundaries

- `src`: [`./src/README.md`](./src/README.md) - Submodule `src` for the `pmcd` PMDA (`pmcd.c`).

## Interface

- From `./src/`: `[pmcd.c:pmie_t]` — typedef structure/enum
- From `./src/`: `[pmcd.c:pmcd_whoami_t]` — typedef structure/enum
- From `./src/`: `[pmcd.c:pmcd_container_t]` — typedef structure/enum

## Invariants

- From `./src/`: `[pmcd.c:PM_ERR_INST]` — PCP error boundary check
- From `./src/`: `[pmcd.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant

## Side Effects

- From `./src/`: `[pmcd.c:pmdaDSO]` — registers PMDA with PMCD and processes metric fetch/instance PDUs
- From `./src/`: `[pmcd.c:pmStore]` — queries or mutates PCP metric context over PMAPI

## Verification

- Run: `cd qa && ./check`

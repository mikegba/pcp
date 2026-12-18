# src

## Overview

Submodule `src` for the `mmv` PMDA (`mmv.c`).

## Interface

- `[mmv.c:stats_t]` — typedef structure/enum
- `[mmv.c:agent_t]` — typedef structure/enum
- `[mmv.c:pmproxy_init]` — public function
- `[mmv.c:mmv_init]` — public function
- `[mmv.c:main]` — CLI entry point
- `[mmv.c:longopts]` — `pmLongOptions` descriptor table

## Invariants

- `[mmv.c:PM_ERR_INDOM]` — PCP error boundary check
- `[mmv.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant

## Side Effects

- `[mmv.c:pmdaDSO]` — registers PMDA with PMCD and processes metric fetch/instance PDUs
- `[mmv.c:open]` — performs local filesystem or procfs/sysfs I/O
- `[mmv.c:mmap]` — maps or mutates shared memory segments

## Verification

- Run: `cd qa && ./check`

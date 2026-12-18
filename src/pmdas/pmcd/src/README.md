# src

## Overview

Submodule `src` for the `pmcd` PMDA (`pmcd.c`).

## Interface

- `[pmcd.c:pmie_t]` — typedef structure/enum
- `[pmcd.c:pmcd_whoami_t]` — typedef structure/enum
- `[pmcd.c:pmcd_container_t]` — typedef structure/enum
- `[pmcd.c:perctx_t]` — typedef structure/enum
- `[pmcd.c:pmcd_init]` — public function

## Invariants

- `[pmcd.c:PM_ERR_INST]` — PCP error boundary check
- `[pmcd.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant

## Side Effects

- `[pmcd.c:pmdaDSO]` — registers PMDA with PMCD and processes metric fetch/instance PDUs
- `[pmcd.c:pmStore]` — queries or mutates PCP metric context over PMAPI
- `[pmcd.c:connect]` — performs network / IPC socket I/O
- `[pmcd.c:open]` — performs local filesystem or procfs/sysfs I/O
- `[pmcd.c:executable]` — spawns external child processes
- `[pmcd.c:mmap]` — maps or mutates shared memory segments

## Verification

- Run: `cd qa && ./check`

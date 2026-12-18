# src

## Overview

Core implementation module (`src/libpcp_pmcd/src`) for `libpcp_pmcd`, providing PCP library routines (`client.c, data.c, trace.c`).

## Interface

- `[client.c:GetClient]` — public function
- `[client.c:SetClientAttribute]` — public function
- `[client.c:ShowClients]` — public function
- `[data.c:pmcd_agent]` — public function
- `[data.c:pmcd_openfds_sethi]` — public function
- `[trace.c:tracebuf]` — typedef structure/enum
- `[trace.c:pmcd_init_trace]` — public function
- `[trace.c:pmcd_usdt_trace]` — public function
- `[trace.c:pmcd_trace]` — public function
- `[trace.c:pmcd_dump_trace]` — public function

## Invariants

- None

## Side Effects

- `[data.c:pmFetch]` — queries or mutates PCP metric context over PMAPI
- `[data.c:open]` — performs local filesystem or procfs/sysfs I/O
- `[trace.c:socket]` — performs network / IPC socket I/O

## Verification

- Run: `cd qa && ./check`

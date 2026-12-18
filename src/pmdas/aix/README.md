# aix

## Overview

Performance Metrics Domain Agent (PMDA) for `aix`, collecting and exporting `aix` subsystem metrics to `pmcd` (`common.h, aix.c, cpu.c, cpu_total.c`).

## Interface

- `[common.h:method_t]` — typedef structure/enum
- `[common.h:metricdesc_t]` — typedef structure/enum
- `[common.h:M_CPU_TOTAL]` — macro / constant definition
- `[common.h:M_CPU]` — macro / constant definition
- `[common.h:M_DISK_TOTAL]` — macro / constant definition
- `[common.h:M_DISK]` — macro / constant definition
- `[common.h:M_NETIF]` — macro / constant definition
- `[common.h:M_NETBUF]` — macro / constant definition
- `[common.h:M_PROTO]` — macro / constant definition
- `[common.h:M_MEM_TOTAL]` — macro / constant definition
- `[common.h:OFF_NOVALUES]` — macro / constant definition
- `[common.h:OFF_DERIVED]` — macro / constant definition
- `[common.h:init_data]` — public declaration
- `[common.h:cpu_total_init]` — public declaration
- `[common.h:cpu_total_prefetch]` — public declaration
- `[aix.c:aix_init]` — public function
- `[aix.c:main]` — CLI entry point
- `[aix.c:longopts]` — `pmLongOptions` descriptor table
- `[cpu.c:cpu_init]` — public function
- `[cpu.c:cpu_prefetch]` — public function

## Invariants

- `[aix.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant

## Side Effects

- `[common.h:write]` — performs local filesystem or procfs/sysfs I/O
- `[aix.c:pmdaDSO]` — registers PMDA with PMCD and processes metric fetch/instance PDUs
- `[data.c:write]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

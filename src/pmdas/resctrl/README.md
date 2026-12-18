# resctrl

## Overview

Performance Metrics Domain Agent (PMDA) for `resctrl`, collecting and exporting `resctrl` subsystem metrics to `pmcd` (`resctrl.c`).

## Interface

- `[resctrl.c:llc_metrics]` — typedef structure/enum
- `[resctrl.c:resctrl_init]` — public function
- `[resctrl.c:main]` — CLI entry point
- `[resctrl.c:indomtab]` — `pmdaIndom` descriptor table
- `[resctrl.c:metrictab]` — `pmdaMetric` descriptor table
- `[resctrl.c:longopts]` — `pmLongOptions` descriptor table

## Invariants

- `[resctrl.c:PM_ERR_INST]` — PCP error boundary check
- `[resctrl.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant

## Side Effects

- `[resctrl.c:pmdaDSO]` — registers PMDA with PMCD and processes metric fetch/instance PDUs
- `[resctrl.c:pmFetch]` — queries or mutates PCP metric context over PMAPI
- `[resctrl.c:fopen]` — performs local filesystem or procfs/sysfs I/O
- `[resctrl.c:system]` — spawns external child processes

## Verification

- Run: `cd qa && ./check`

# infiniband

## Overview

Performance Metrics Domain Agent (PMDA) for `infiniband`, collecting and exporting `infiniband` subsystem metrics to `pmcd` (`ibpmda.h, ib.c, pmda.c`).

## Interface

- `[ibpmda.h:IB_HCA_INDOM]` — macro / constant definition
- `[ibpmda.h:IB_PORT_INDOM]` — macro / constant definition
- `[ibpmda.h:IB_CNT_INDOM]` — macro / constant definition
- `[ibpmda.h:IB_PORTINFO_UPDATE]` — macro / constant definition
- `[ibpmda.h:IB_HCA_PERF_UPDATE]` — macro / constant definition
- `[ibpmda.h:IB_SWITCH_PERF_UPDATE]` — macro / constant definition
- `[ibpmda.h:IB_CM_STATS_UPDATE]` — macro / constant definition
- `[ibpmda.h:ARRAYSZ]` — macro / constant definition
- `[ibpmda.h:ibpmda_init]` — public declaration
- `[ibpmda.h:ib_fetch_val]` — public declaration
- `[ibpmda.h:ib_load_config]` — public declaration
- `[ibpmda.h:ib_rearm_for_update]` — public declaration
- `[ibpmda.h:ib_reset_perfcounters]` — public declaration
- `[ibpmda.h:ib_store]` — public declaration
- `[ib.c:local_port_t]` — typedef structure/enum
- `[ib.c:hca_state_t]` — typedef structure/enum
- `[ib.c:mad_counter_t]` — typedef structure/enum
- `[ib.c:mad_cnt_desc_t]` — typedef structure/enum
- `[ib.c:port_state_t]` — typedef structure/enum
- `[ib.c:print]` — public function

## Invariants

- `[ibpmda.h:pmdaInterface]` — PMDA domain and interface version negotiation invariant
- `[ib.c:PM_ERR_VALUE]` — PCP error boundary check
- `[pmda.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant

## Side Effects

- `[ib.c:open]` — performs local filesystem or procfs/sysfs I/O
- `[ib.c:executable]` — spawns external child processes
- `[pmda.c:pmdaDSO]` — registers PMDA with PMCD and processes metric fetch/instance PDUs
- `[pmda.c:write]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

# src

## Overview

Submodule `src` for the `sample` PMDA (`events.h, percontext.h, proc.h, events.c`).

## Interface

- `[events.h:init_events]` — public declaration
- `[events.h:sample_fetch_events]` — public declaration
- `[events.h:event_set_fetch_count]` — public declaration
- `[events.h:event_get_fetch_count]` — public declaration
- `[events.h:sample_fetch_highres_events]` — public declaration
- `[events.h:event_set_highres_fetch_count]` — public declaration
- `[events.h:event_get_highres_fetch_count]` — public declaration
- `[percontext.h:CTX_ALL]` — macro / constant definition
- `[percontext.h:sample_get_recv]` — public declaration
- `[percontext.h:sample_get_xmit]` — public declaration
- `[percontext.h:sample_clr_recv]` — public declaration
- `[percontext.h:sample_clr_xmit]` — public declaration
- `[percontext.h:sample_inc_recv]` — public declaration
- `[percontext.h:sample_inc_xmit]` — public declaration
- `[percontext.h:sample_ctx_fetch]` — public declaration
- `[percontext.h:sample_ctx_end]` — public declaration
- `[proc.h:proc_reset]` — public declaration
- `[proc.h:proc_redo_indom]` — public declaration
- `[proc.h:proc_get_ordinal]` — public declaration
- `[proc.h:proc_get_exec]` — public declaration

## Invariants

- `[percontext.c:PM_ERR_NOCONTEXT]` — PCP error boundary check
- `[pmda.c:PM_ERR_PMDANOTREADY]` — PCP error boundary check
- `[pmda.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant
- `[sample.c:PM_ERR_NOAGENT]` — PCP error boundary check
- `[sample.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant

## Side Effects

- `[pmda.c:pmdaMain]` — registers PMDA with PMCD and processes metric fetch/instance PDUs
- `[pmda.c:__pmSendError]` — performs network / IPC socket I/O
- `[pmda.c:signal]` — installs process signal handlers
- `[sample.c:pmdaDSO]` — registers PMDA with PMCD and processes metric fetch/instance PDUs
- `[sample.c:pmFetch]` — queries or mutates PCP metric context over PMAPI
- `[sample.c:fopen]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

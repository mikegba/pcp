# darwin_proc

## Overview

Performance Metrics Domain Agent (PMDA) for `darwin_proc`, collecting and exporting `darwin_proc` subsystem metrics to `pmcd` (`contexts.h, kinfo_proc.h, contexts.c, kinfo_proc.c`).

## Interface

- `[contexts.h:proc_perctx_t]` — typedef structure/enum
- `[contexts.h:proc_context_init]` — public declaration
- `[contexts.h:proc_ctx_attrs]` — public declaration
- `[contexts.h:proc_ctx_end]` — public declaration
- `[contexts.h:proc_ctx_getuid]` — public declaration
- `[contexts.h:proc_ctx_access]` — public declaration
- `[contexts.h:proc_ctx_revert]` — public declaration
- `[contexts.h:proc_ctx_threads]` — public declaration
- `[contexts.h:proc_ctx_set_threads]` — public declaration
- `[kinfo_proc.h:darwin_proc_t]` — typedef structure/enum
- `[kinfo_proc.h:darwin_runq_t]` — typedef structure/enum
- `[kinfo_proc.h:PROC_CMD_MAXLEN]` — macro / constant definition
- `[kinfo_proc.h:PROC_FLAG_VALID]` — macro / constant definition
- `[kinfo_proc.h:PROC_FLAG_PINFO]` — macro / constant definition
- `[kinfo_proc.h:PROC_FLAG_THREAD]` — macro / constant definition
- `[kinfo_proc.h:PROC_FLAG_STUCK]` — macro / constant definition
- `[kinfo_proc.h:proc_strings_lookup]` — public declaration
- `[kinfo_proc.h:proc_strings_insert]` — public declaration
- `[kinfo_proc.h:darwin_refresh_processes]` — public declaration
- `[contexts.c:proc_ctx_end]` — public function

## Invariants

- `[contexts.c:PM_ERR_NOCONTEXT]` — PCP error boundary check
- `[contexts.c:getuid]` — process privilege / identity invariant
- `[kinfo_proc.c:assert]` — runtime assertion invariant
- `[pmda.c:PM_ERR_PERMISSION]` — PCP error boundary check
- `[pmda.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant

## Side Effects

- `[kinfo_proc.h:socket]` — performs network / IPC socket I/O
- `[kinfo_proc.h:open]` — performs local filesystem or procfs/sysfs I/O
- `[contexts.c:fopen]` — performs local filesystem or procfs/sysfs I/O
- `[kinfo_proc.c:socket]` — performs network / IPC socket I/O
- `[kinfo_proc.c:exec_path]` — spawns external child processes
- `[pmda.c:pmdaDSO]` — registers PMDA with PMCD and processes metric fetch/instance PDUs

## Verification

- Run: `cd qa && ./check`

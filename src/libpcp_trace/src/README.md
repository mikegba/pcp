# src

## Overview

Core implementation module (`src/libpcp_trace/src`) for `libpcp_trace`, providing PCP library routines (`hash.h, ftrace.c, hash.c, p_ack.c`).

## Interface

- `[hash.h:__pmHashEl]` — data structure / class definition
- `[hash.h:__pmHashTab]` — data structure / class definition
- `[hash.h:PM_HASH_SHFT]` — macro / constant definition
- `[hash.h:PM_HASH_SIZE]` — macro / constant definition
- `[hash.h:int]` — public declaration
- `[hash.h:void]` — public declaration
- `[hash.h:__pmhashinit]` — public declaration
- `[hash.h:__pmhashtrunc]` — public declaration
- `[hash.h:__pmhashinsert]` — public declaration
- `[hash.h:__pmhashlookup]` — public declaration
- `[hash.h:__pmhashtraverse]` — public declaration
- `[ftrace.c:pmtracebegin_]` — public function
- `[ftrace.c:pmtraceend_]` — public function
- `[ftrace.c:pmtraceabort_]` — public function
- `[ftrace.c:pmtracepoint_]` — public function
- `[ftrace.c:pmtracecounter_]` — public function
- `[ftrace.c:pmtraceerrstr_]` — public function
- `[ftrace.c:pmtracestate_]` — public function
- `[hash.c:__pmhashinit]` — public function
- `[hash.c:__pmhashtrunc]` — public function

## Invariants

- `[trace.c:pthread_mutex_lock]` — thread-safety synchronization invariant

## Side Effects

- `[pdu.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[pdu.c:signal]` — installs process signal handlers
- `[trace.c:connect]` — performs network / IPC socket I/O
- `[trace.c:signal]` — installs process signal handlers

## Verification

- Run: `cd qa && ./check`

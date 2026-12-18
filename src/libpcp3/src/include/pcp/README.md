# pcp

## Overview

Core implementation module (`src/libpcp3/src/include/pcp`) for `libpcp3`, providing PCP library routines (`config32.h, config64.h, deprecated.h, fault.h`).

## Interface

- `[config32.h:HAVE_32BIT_LONG]` — macro / constant definition
- `[config32.h:HAVE_32BIT_PTR]` — macro / constant definition
- `[config32.h:PM_PAD_RESULT]` — macro / constant definition
- `[config32.h:PM_PAD_TIMESPEC]` — macro / constant definition
- `[config64.h:HAVE_64BIT_LONG]` — macro / constant definition
- `[config64.h:HAVE_64BIT_PTR]` — macro / constant definition
- `[deprecated.h:DBG_TRACE_PDU]` — macro / constant definition
- `[deprecated.h:DBG_TRACE_FETCH]` — macro / constant definition
- `[deprecated.h:DBG_TRACE_PROFILE]` — macro / constant definition
- `[deprecated.h:DBG_TRACE_VALUE]` — macro / constant definition
- `[deprecated.h:DBG_TRACE_CONTEXT]` — macro / constant definition
- `[deprecated.h:DBG_TRACE_INDOM]` — macro / constant definition
- `[deprecated.h:DBG_TRACE_PDUBUF]` — macro / constant definition
- `[deprecated.h:DBG_TRACE_LOG]` — macro / constant definition
- `[deprecated.h:DBG_TRACE_LOGMETA]` — macro / constant definition
- `[deprecated.h:DBG_TRACE_OPTFETCH]` — macro / constant definition
- `[deprecated.h:DBG_TRACE_AF]` — macro / constant definition
- `[deprecated.h:DBG_TRACE_APPL0]` — macro / constant definition
- `[deprecated.h:__pmSetProgname]` — public declaration
- `[deprecated.h:__pmParseDebug]` — public declaration

## Invariants

- `[deprecated.h:__pmSetProcessIdentity]` — process privilege / identity invariant
- `[libpcp.h:PM_LOCK]` — thread-safety synchronization invariant
- `[pmapi.h:getopt]` — CLI option validation invariant
- `[pmapi.h:PM_ERR_BASE2]` — PCP error boundary check
- `[pmda.h:getopt]` — CLI option validation invariant
- `[pmda.h:PM_ERR_PMDAREADY]` — PCP error boundary check
- `[pmda.h:pmdaInit]` — PMDA domain and interface version negotiation invariant

## Side Effects

- `[libpcp.h:pmFetch]` — queries or mutates PCP metric context over PMAPI
- `[libpcp.h:connect]` — performs network / IPC socket I/O
- `[libpcp.h:write]` — performs local filesystem or procfs/sysfs I/O
- `[libpcp.h:system]` — spawns external child processes
- `[libpcp.h:signal]` — installs process signal handlers
- `[pmapi.h:pmLookupName]` — queries or mutates PCP metric context over PMAPI
- `[pmapi.h:socket]` — performs network / IPC socket I/O
- `[pmapi.h:open]` — performs local filesystem or procfs/sysfs I/O
- `[pmapi.h:signal]` — installs process signal handlers
- `[pmda.h:pmdaMain]` — registers PMDA with PMCD and processes metric fetch/instance PDUs

## Verification

- Run: `cd qa && ./check`

# src

## Overview

Core implementation of the `pmlogger` performance metrics archive logging daemon (`pmlogger.c, fetch.c, callback.c, dopdu.c`).

## Interface

- `[logger.h:task_t]` — typedef structure/enum
- `[logger.h:dynroot_t]` — typedef structure/enum
- `[logger.h:insthist_t]` — typedef structure/enum
- `[logger.h:pmidhist_t]` — typedef structure/enum
- `[logger.h:logpush_t]` — typedef structure/enum
- `[logger.h:GLOBAL]` — macro / constant definition
- `[logger.h:INSPEC]` — macro / constant definition
- `[logger.h:PM_OP_LOG_ADV]` — macro / constant definition
- `[logger.h:PM_OP_LOG_MAND]` — macro / constant definition
- `[logger.h:PM_OP_LOG_ENQ]` — macro / constant definition
- `[logger.h:PM_OP_NONE]` — macro / constant definition
- `[logger.h:PM_OP_ALL]` — macro / constant definition
- `[logger.h:pass0]` — public declaration
- `[logger.h:cache_lookup]` — public declaration
- `[logger.h:cache_free]` — public declaration
- `[callback.c:lastfetch_t]` — typedef structure/enum
- `[callback.c:AFctl_t]` — typedef structure/enum
- `[callback.c:log_callback]` — public function
- `[callback.c:do_work]` — public function
- `[callback.c:putmark]` — public function

## Invariants

- `[callback.c:assert]` — runtime assertion invariant
- `[callback.c:PM_ERR_INDOM_LOG]` — PCP error boundary check
- `[dopdu.c:assert]` — runtime assertion invariant
- `[dopdu.c:PM_ERR_PERMISSION]` — PCP error boundary check
- `[fetch.c:PM_UNLOCK]` — thread-safety synchronization invariant
- `[fetch.c:PM_ERR_TOOSMALL]` — PCP error boundary check
- `[pass0.c:PM_ERR_NONLEAF]` — PCP error boundary check
- `[pmlogger.c:PM_UNLOCK]` — thread-safety synchronization invariant
- `[pmlogger.c:pmgetopt_r]` — CLI option validation invariant
- `[pmlogger.c:PM_ERR_IPC]` — PCP error boundary check

## Side Effects

- `[logger.h:signal]` — installs process signal handlers
- `[callback.c:pmFetch]` — queries or mutates PCP metric context over PMAPI
- `[callback.c:__pmDecodeResult]` — performs network / IPC socket I/O
- `[callback.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[callback.c:signal]` — installs process signal handlers
- `[checks.c:pmLookupName]` — queries or mutates PCP metric context over PMAPI
- `[dopdu.c:__pmSendError]` — performs network / IPC socket I/O
- `[dopdu.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[error.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[fetch.c:__pmSendProfile]` — performs network / IPC socket I/O

## Verification

- Run: `cd qa && ./check`

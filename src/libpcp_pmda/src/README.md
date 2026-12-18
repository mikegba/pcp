# src

## Overview

Core implementation module (`src/libpcp_pmda/src`) for `libpcp_pmda`, providing PCP library routines (`libdefs.h, queues.h, cache.c, callback.c`).

## Interface

- `[libdefs.h:e_ext_t]` — typedef structure/enum
- `[libdefs.h:HAVE_V_TWO]` — macro / constant definition
- `[libdefs.h:HAVE_V_FOUR]` — macro / constant definition
- `[libdefs.h:HAVE_V_FIVE]` — macro / constant definition
- `[libdefs.h:HAVE_V_SIX]` — macro / constant definition
- `[libdefs.h:HAVE_V_SEVEN]` — macro / constant definition
- `[libdefs.h:HAVE_ANY]` — macro / constant definition
- `[libdefs.h:hash]` — public declaration
- `[libdefs.h:logmsg]` — public declaration
- `[libdefs.h:pmdaNodeLookup]` — public declaration
- `[queues.h:name]` — data structure / class definition
- `[queues.h:event_t]` — typedef structure/enum
- `[queues.h:event_queue_t]` — typedef structure/enum
- `[queues.h:event_clientq_t]` — typedef structure/enum
- `[queues.h:event_client_t]` — typedef structure/enum
- `[queues.h:_TAILQ_HEAD]` — macro / constant definition
- `[queues.h:TAILQ_HEAD]` — macro / constant definition
- `[queues.h:_TAILQ_ENTRY]` — macro / constant definition
- `[queues.h:TAILQ_ENTRY]` — macro / constant definition
- `[queues.h:TAILQ_INIT]` — macro / constant definition

## Invariants

- `[libdefs.h:pmdaInterface]` — PMDA domain and interface version negotiation invariant
- `[cache.c:PM_ERR_GENERIC]` — PCP error boundary check
- `[callback.c:PM_ERR_INDOM]` — PCP error boundary check
- `[dynamic.c:assert]` — runtime assertion invariant
- `[events.c:PM_ERR_NOCONTEXT]` — PCP error boundary check
- `[mainloop.c:PM_ERR_EOF]` — PCP error boundary check
- `[mainloop.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant
- `[open.c:pmgetopt_r]` — CLI option validation invariant
- `[open.c:PM_ERR_GENERIC]` — PCP error boundary check
- `[open.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant

## Side Effects

- `[libdefs.h:pmdaDSO]` — registers PMDA with PMCD and processes metric fetch/instance PDUs
- `[cache.c:mkdir]` — performs local filesystem or procfs/sysfs I/O
- `[help.c:open]` — performs local filesystem or procfs/sysfs I/O
- `[mainloop.c:pmdaMain]` — registers PMDA with PMCD and processes metric fetch/instance PDUs
- `[mainloop.c:__pmSendError]` — performs network / IPC socket I/O
- `[open.c:pmdaConnect]` — registers PMDA with PMCD and processes metric fetch/instance PDUs
- `[open.c:socket]` — performs network / IPC socket I/O
- `[open.c:open]` — performs local filesystem or procfs/sysfs I/O
- `[open.c:system]` — spawns external child processes
- `[pduroot.c:open]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

# src

## Overview

Submodule `src` for the `trace` PMDA (`client.h, comms.h, data.h, client.c`).

## Interface

- `[client.h:status]` — typedef structure/enum
- `[client.h:acceptClient]` — public declaration
- `[client.h:deleteClient]` — public declaration
- `[client.h:showClients]` — public declaration
- `[comms.h:TR_OP_NONE]` — macro / constant definition
- `[comms.h:TR_OP_SEND]` — macro / constant definition
- `[comms.h:TR_OP_ALL]` — macro / constant definition
- `[data.h:instdata_t]` — typedef structure/enum
- `[data.h:hashdata_t]` — typedef structure/enum
- `[data.h:statlist_t]` — typedef structure/enum
- `[data.h:ringbuf_t]` — typedef structure/enum
- `[data.h:instcmp]` — public declaration
- `[data.h:instdel]` — public declaration
- `[data.h:instprint]` — public declaration
- `[data.h:datacmp]` — public declaration
- `[data.h:datadel]` — public declaration
- `[data.h:dataprint]` — public declaration
- `[data.h:debuglibrary]` — public declaration
- `[client.c:acceptClient]` — public function
- `[client.c:deleteClient]` — public function

## Invariants

- `[comms.c:PM_ERR_PERMISSION]` — PCP error boundary check
- `[comms.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant
- `[pmda.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant
- `[trace.c:PM_ERR_INST]` — PCP error boundary check
- `[trace.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant

## Side Effects

- `[client.h:socket]` — performs network / IPC socket I/O
- `[client.h:write]` — performs local filesystem or procfs/sysfs I/O
- `[comms.h:write]` — performs local filesystem or procfs/sysfs I/O
- `[comms.c:connect]` — performs network / IPC socket I/O
- `[comms.c:signal]` — installs process signal handlers
- `[data.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[pmda.c:pmdaDaemon]` — registers PMDA with PMCD and processes metric fetch/instance PDUs
- `[pmda.c:connect]` — performs network / IPC socket I/O
- `[pmda.c:write]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

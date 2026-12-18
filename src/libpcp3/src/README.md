# src

## Overview

Core implementation module (`src/libpcp3/src`) for `libpcp3`, providing PCP library routines (`compiler.h, derive.h, internal.h, sha256.h`).

## Interface

- `[compiler.h:_PCP_HIDDEN]` — macro / constant definition
- `[derive.h:val_t]` — typedef structure/enum
- `[derive.h:info_t]` — typedef structure/enum
- `[derive.h:pattern_t]` — typedef structure/enum
- `[derive.h:instctl_t]` — typedef structure/enum
- `[derive.h:data]` — typedef structure/enum
- `[derive.h:dm_t]` — typedef structure/enum
- `[derive.h:ctl_t]` — typedef structure/enum
- `[derive.h:QUEST_BIND_NOW]` — macro / constant definition
- `[derive.h:QUEST_BIND_LAZY]` — macro / constant definition
- `[derive.h:QUEST_BIND_UNKNOWN]` — macro / constant definition
- `[derive.h:QUEST_BIND_LEFT]` — macro / constant definition
- `[derive.h:QUEST_BIND_RIGHT]` — macro / constant definition
- `[internal.h:__pmSockAddr]` — data structure / class definition
- `[internal.h:__pmHostEnt]` — data structure / class definition
- `[internal.h:__pmServerPresence]` — data structure / class definition
- `[internal.h:__pmTPD]` — typedef structure/enum
- `[internal.h:__pmServiceInfo]` — typedef structure/enum
- `[internal.h:__pmServiceDiscoveryOptions]` — typedef structure/enum
- `[internal.h:MAXIMUM]` — macro / constant definition
- `deps`: [`./deps/README.md`](./deps/README.md) - Intermediate blueprint grouping `src/libpcp3/src/deps` subdirectories (jsonsl) within Performance Co-Pilot.
- `include`: [`./include/README.md`](./include/README.md) - Intermediate blueprint grouping `src/libpcp3/src/include` subdirectories (pcp) within Performance Co-Pilot.

## Invariants

- `[internal.h:assert]` — runtime assertion invariant
- `[internal.h:getopt]` — CLI option validation invariant
- `[AF.c:PM_LOCK]` — thread-safety synchronization invariant
- `[AF.c:PM_ERR_THREAD]` — PCP error boundary check
- `[access.c:PM_LOCK]` — thread-safety synchronization invariant
- `[access.c:assert]` — runtime assertion invariant
- `[access.c:PM_ERR_THREAD]` — PCP error boundary check
- `[accounts.c:PM_LOCK]` — thread-safety synchronization invariant
- `[accounts.c:setuid]` — process privilege / identity invariant
- `[auxconnect.c:PM_LOCK]` — thread-safety synchronization invariant

## Side Effects

- `[derive.h:pmFetch]` — queries or mutates PCP metric context over PMAPI
- `[derive.h:bind]` — performs network / IPC socket I/O
- `[internal.h:__pmConnectWithFNDELAY]` — performs network / IPC socket I/O
- `[AF.c:execute]` — spawns external child processes
- `[AF.c:sigaction]` — installs process signal handlers
- `[access.c:socket]` — performs network / IPC socket I/O
- `[access.c:system]` — spawns external child processes
- `[auxconnect.c:connect]` — performs network / IPC socket I/O
- `[auxconnect.c:open]` — performs local filesystem or procfs/sysfs I/O
- `[auxserver.c:connect]` — performs network / IPC socket I/O

## Verification

- Run: `cd qa && ./check`

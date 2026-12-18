# pipe

## Overview

Performance Metrics Domain Agent (PMDA) for `pipe`, collecting and exporting `pipe` subsystem metrics to `pmcd` (`event.h, util.h, pipe.c, event.c`).

## Interface

- `[event.h:pipe_command]` — typedef structure/enum
- `[event.h:pipe_groot]` — typedef structure/enum
- `[event.h:pipe_client]` — typedef structure/enum
- `[event.h:pipe_acl]` — typedef structure/enum
- `[event.h:event_acl]` — public declaration
- `[event.h:event_indom]` — public declaration
- `[event.h:event_init]` — public declaration
- `[event.h:event_client_access]` — public declaration
- `[event.h:event_client_shutdown]` — public declaration
- `[event.h:event_child_shutdown]` — public declaration
- `[event.h:event_capture]` — public declaration
- `[event.h:event_config]` — public declaration
- `[event.h:event_config_dir]` — public declaration
- `[event.h:event_queueid]` — public declaration
- `[event.h:event_qactive]` — public declaration
- `[util.h:start_cmd]` — public declaration
- `[util.h:stop_cmd]` — public declaration
- `[util.h:wait_cmd]` — public declaration
- `[pipe.c:pipe_setfd]` — public function
- `[pipe.c:pipe_clearfd]` — public function

## Invariants

- `[pipe.c:PM_ERR_PMID]` — PCP error boundary check
- `[pipe.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant
- `[event.c:assert]` — runtime assertion invariant
- `[event.c:PM_ERR_PERMISSION]` — PCP error boundary check

## Side Effects

- `[pipe.c:pmdaDaemon]` — registers PMDA with PMCD and processes metric fetch/instance PDUs
- `[pipe.c:system]` — spawns external child processes
- `[pipe.c:signal]` — installs process signal handlers
- `[event.c:fopen]` — performs local filesystem or procfs/sysfs I/O
- `[util.c:open]` — performs local filesystem or procfs/sysfs I/O
- `[util.c:__pmProcessCreate]` — spawns external child processes
- `[util.c:signal]` — installs process signal handlers

## Verification

- Run: `cd qa && ./check`

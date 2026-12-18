# logger

## Overview

Performance Metrics Domain Agent (PMDA) for `logger`, collecting and exporting `logger` subsystem metrics to `pmcd` (`event.h, util.h, logger.c, event.c`).

## Interface

- `[event.h:event_logfile_t]` — typedef structure/enum
- `[event.h:event_init]` — public declaration
- `[event.h:event_shutdown]` — public declaration
- `[event.h:event_refresh]` — public declaration
- `[event.h:event_config]` — public declaration
- `[event.h:event_logcount]` — public declaration
- `[event.h:event_pmid]` — public declaration
- `[event.h:event_queueid]` — public declaration
- `[event.h:event_pathsize]` — public declaration
- `[event.h:event_pathname]` — public declaration
- `[event.h:event_pmnsname]` — public declaration
- `[event.h:event_decoder]` — public declaration
- `[event.h:event_regex_alloc]` — public declaration
- `[event.h:event_regex_apply]` — public declaration
- `[event.h:event_regex_release]` — public declaration
- `[util.h:lstrip]` — public declaration
- `[util.h:rstrip]` — public declaration
- `[util.h:start_cmd]` — public declaration
- `[util.h:stop_cmd]` — public declaration
- `[logger.c:dynamic_metric_info_t]` — typedef structure/enum

## Invariants

- `[logger.c:PM_ERR_PMID]` — PCP error boundary check
- `[logger.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant
- `[event.c:PM_ERR_BADSTORE]` — PCP error boundary check
- `[event.c:pmdaInit]` — PMDA domain and interface version negotiation invariant

## Side Effects

- `[logger.c:pmdaDaemon]` — registers PMDA with PMCD and processes metric fetch/instance PDUs
- `[logger.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[event.c:open]` — performs local filesystem or procfs/sysfs I/O
- `[util.c:open]` — performs local filesystem or procfs/sysfs I/O
- `[util.c:__pmProcessCreate]` — spawns external child processes
- `[util.c:signal]` — installs process signal handlers

## Verification

- Run: `cd qa && ./check`

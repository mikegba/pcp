# weblog

## Overview

Performance Metrics Domain Agent (PMDA) for `weblog`, collecting and exporting `weblog` subsystem metrics to `pmcd` (`weblog.h, weblog.c, check_match.c, pmda.c`).

## Interface

- `[weblog.h:FileInfo]` — typedef structure/enum
- `[weblog.h:WebCount]` — typedef structure/enum
- `[weblog.h:WebServer]` — typedef structure/enum
- `[weblog.h:WebSproc]` — typedef structure/enum
- `[weblog.h:WebRegex]` — typedef structure/enum
- `[weblog.h:FIBUFSIZE]` — macro / constant definition
- `[weblog.h:DORMANT_WARN]` — macro / constant definition
- `[weblog.h:openLogFile]` — public declaration
- `[weblog.h:probe]` — public declaration
- `[weblog.h:refresh]` — public declaration
- `[weblog.h:refreshAll]` — public declaration
- `[weblog.h:sprocMain]` — public declaration
- `[weblog.h:web_init]` — public declaration
- `[weblog.h:logmessage]` — public declaration
- `[weblog.h:wl_indomTable]` — `pmdaIndom` descriptor table
- `[weblog.c:WebMetric]` — typedef structure/enum
- `[weblog.c:wl_gets]` — public function
- `[weblog.c:openLogFile]` — public function
- `[weblog.c:sprocMain]` — public function
- `[weblog.c:refresh]` — public function

## Invariants

- `[weblog.h:pmdaInterface]` — PMDA domain and interface version negotiation invariant
- `[weblog.c:PM_ERR_PMID]` — PCP error boundary check
- `[weblog.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant
- `[pmda.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant
- `[server.sh:PCP_DIR]` — requires PCP environment configuration (`pcp.env`) to be sourced

## Side Effects

- `[weblog.h:write]` — performs local filesystem or procfs/sysfs I/O
- `[weblog.c:pmdaDSO]` — registers PMDA with PMCD and processes metric fetch/instance PDUs
- `[weblog.c:open]` — performs local filesystem or procfs/sysfs I/O
- `[weblog.c:signal]` — installs process signal handlers
- `[check_match.c:fopen]` — performs local filesystem or procfs/sysfs I/O
- `[pmda.c:pmdaDaemon]` — registers PMDA with PMCD and processes metric fetch/instance PDUs
- `[pmda.c:connect]` — performs network / IPC socket I/O
- `[pmda.c:open]` — performs local filesystem or procfs/sysfs I/O
- `[pmda.c:signal]` — installs process signal handlers
- `[server.sh:rm]` — creates, rotates, or removes filesystem logs/archives/configs

## Verification

- Run: `cd qa && ./check`

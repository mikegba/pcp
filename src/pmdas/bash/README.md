# bash

## Overview

Performance Metrics Domain Agent (PMDA) for `bash`, collecting and exporting `bash` subsystem metrics to `pmcd` (`event.h, bash.c, bashproc.sh, event.c`).

## Interface

- `[event.h:bash_process_t]` — typedef structure/enum
- `[event.h:bash_trace_t]` — typedef structure/enum
- `[event.h:MINIMUM_VERSION]` — macro / constant definition
- `[event.h:MAXIMUM_VERSION]` — macro / constant definition
- `[event.h:event_init]` — public declaration
- `[event.h:event_refresh]` — public declaration
- `[event.h:event_start]` — public declaration
- `[event.h:process_stat_timestamp]` — public declaration
- `[event.h:extract_int]` — public declaration
- `[event.h:extract_str]` — public declaration
- `[event.h:extract_cmd]` — public declaration
- `[bash.c:bash_main]` — public function
- `[bash.c:bash_init]` — public function
- `[bash.c:main]` — CLI entry point
- `[bash.c:indoms]` — `pmdaIndom` descriptor table
- `[bash.c:metrics]` — `pmdaMetric` descriptor table
- `[bash.c:longopts]` — `pmLongOptions` descriptor table
- `[bashproc.sh:pcp_trace]` — shell function
- `[event.c:process_stat_timestamp]` — public function
- `[event.c:event_start]` — public function

## Invariants

- `[bash.c:PM_ERR_PMID]` — PCP error boundary check
- `[bash.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant
- `[test-child.sh:PCP_CONF]` — requires PCP environment configuration (`pcp.env`) to be sourced
- `[test-trace.sh:PCP_CONF]` — requires PCP environment configuration (`pcp.env`) to be sourced

## Side Effects

- `[bash.c:pmdaDaemon]` — registers PMDA with PMCD and processes metric fetch/instance PDUs
- `[bash.c:signal]` — installs process signal handlers
- `[event.c:open]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

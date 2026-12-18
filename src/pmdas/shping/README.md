# shping

## Overview

Performance Metrics Domain Agent (PMDA) for `shping`, collecting and exporting `shping` subsystem metrics to `pmcd` (`shping.h, shping.c, pmda.c`).

## Interface

- `[shping.h:cmd_t]` — typedef structure/enum
- `[shping.h:STATUS_NOTYET]` — macro / constant definition
- `[shping.h:STATUS_OK]` — macro / constant definition
- `[shping.h:STATUS_EXIT]` — macro / constant definition
- `[shping.h:STATUS_SIG]` — macro / constant definition
- `[shping.h:STATUS_TIMEOUT]` — macro / constant definition
- `[shping.h:STATUS_SYS]` — macro / constant definition
- `[shping.h:shping_init]` — public declaration
- `[shping.h:logmessage]` — public declaration
- `[shping.h:indomtab]` — `pmdaIndom` descriptor table
- `[shping.c:logmessage]` — public function
- `[shping.c:shping_init]` — public function
- `[shping.c:indomtab]` — `pmdaIndom` descriptor table
- `[shping.c:metrics]` — `pmdaMetric` descriptor table
- `[pmda.c:onchld]` — public function
- `[pmda.c:usage]` — public function
- `[pmda.c:main]` — CLI entry point

## Invariants

- `[shping.h:pmdaInterface]` — PMDA domain and interface version negotiation invariant
- `[shping.c:PM_ERR_TIMEOUT]` — PCP error boundary check
- `[shping.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant
- `[pmda.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant

## Side Effects

- `[shping.c:open]` — performs local filesystem or procfs/sysfs I/O
- `[shping.c:CreateProcessA]` — spawns external child processes
- `[shping.c:signal]` — installs process signal handlers
- `[pmda.c:pmdaDaemon]` — registers PMDA with PMCD and processes metric fetch/instance PDUs
- `[pmda.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[pmda.c:executions]` — spawns external child processes
- `[pmda.c:signal]` — installs process signal handlers

## Verification

- Run: `cd qa && ./check`

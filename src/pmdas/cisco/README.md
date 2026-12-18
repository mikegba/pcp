# cisco

## Overview

Performance Metrics Domain Agent (PMDA) for `cisco`, collecting and exporting `cisco` subsystem metrics to `pmcd` (`cisco.h, cisco.c, interface.c, parse.sh`).

## Interface

- `[cisco.h:cisco_t]` — typedef structure/enum
- `[cisco.h:intf_t]` — typedef structure/enum
- `[cisco.h:intf_tab_t]` — typedef structure/enum
- `[cisco.h:CISCO_INDOM]` — macro / constant definition
- `[cisco.h:PWPROMPT]` — macro / constant definition
- `[cisco.h:USERPROMPT]` — macro / constant definition
- `[cisco.h:conn_cisco]` — public declaration
- `[cisco.h:grab_cisco]` — public declaration
- `[cisco.h:dousername]` — public declaration
- `[cisco.h:dopasswd]` — public declaration
- `[cisco.h:mygetwd]` — public declaration
- `[cisco.h:indomtab]` — `pmdaIndom` descriptor table
- `[cisco.c:refresh]` — public function
- `[cisco.c:cisco_init]` — public function
- `[cisco.c:cisco_done]` — public function
- `[cisco.c:metrictab]` — `pmdaMetric` descriptor table
- `[cisco.c:indomtab]` — `pmdaIndom` descriptor table
- `[pmda.c:main]` — CLI entry point
- `[probe.c:mygetfirstwd]` — public function
- `[probe.c:main]` — CLI entry point

## Invariants

- `[cisco.c:PM_ERR_AGAIN]` — PCP error boundary check
- `[cisco.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant
- `[parse.sh:PCP_DIR]` — requires PCP environment configuration (`pcp.env`) to be sourced
- `[pmda.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant
- `[probe.c:getopt]` — CLI option validation invariant

## Side Effects

- `[cisco.h:write]` — performs local filesystem or procfs/sysfs I/O
- `[cisco.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[cisco.c:signal]` — installs process signal handlers
- `[interface.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[pmda.c:pmdaDaemon]` — registers PMDA with PMCD and processes metric fetch/instance PDUs
- `[pmda.c:socket]` — performs network / IPC socket I/O
- `[pmda.c:fopen]` — performs local filesystem or procfs/sysfs I/O
- `[probe.c:socket]` — performs network / IPC socket I/O
- `[probe.c:fopen]` — performs local filesystem or procfs/sysfs I/O
- `[probe.c:signal]` — installs process signal handlers

## Verification

- Run: `cd qa && ./check`

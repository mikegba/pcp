# collectl2pcp

## Overview

Archive importer utility (`collectl2pcp`) converting `collectl` performance data into PCP archive logs (`metrics.h, collectl2pcp.c, cpu.c, disk.c`).

## Interface

- `[metrics.h:metric_t]` — typedef structure/enum
- `[metrics.h:fields_t]` — typedef structure/enum
- `[metrics.h:handler_t]` — typedef structure/enum
- `[metrics.h:LINUX_DOMAIN]` — macro / constant definition
- `[metrics.h:PROC_DOMAIN]` — macro / constant definition
- `[metrics.h:header_handler]` — public declaration
- `[metrics.h:timestamp_flush]` — public declaration
- `[metrics.h:timestamp_handler]` — public declaration
- `[metrics.h:cpu_handler]` — public declaration
- `[metrics.h:proc_handler]` — public declaration
- `[metrics.h:disk_handler]` — public declaration
- `[metrics.h:net_handler]` — public declaration
- `[metrics.h:net_tcp_handler]` — public declaration
- `[metrics.h:net_udp_handler]` — public declaration
- `[metrics.h:loadavg_handler]` — public declaration
- `[collectl2pcp.c:main]` — CLI entry point
- `[collectl2pcp.c:longopts]` — `pmLongOptions` descriptor table
- `[collectl2pcp.c:opts]` — `pmOptions` descriptor table
- `[cpu.c:cpu_handler]` — public function
- `[disk.c:disk_handler]` — public function

## Invariants

- `[collectl2pcp.c:pmGetOptions]` — CLI option validation invariant
- `[util.c:PM_ERR_NAME]` — PCP error boundary check

## Side Effects

- `[collectl2pcp.c:unlink]` — performs local filesystem or procfs/sysfs I/O
- `[collectl2pcp.c:system]` — spawns external child processes
- `[disk.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[metrics.c:listen]` — performs network / IPC socket I/O
- `[metrics.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[metrics.c:signal]` — installs process signal handlers
- `[pmdesc.c:pmNewContext]` — queries or mutates PCP metric context over PMAPI
- `[subsys.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[subsys.c:system]` — spawns external child processes

## Verification

- Run: `cd qa && ./check`

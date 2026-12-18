# freebsd

## Overview

Performance Metrics Domain Agent (PMDA) for `freebsd`, collecting and exporting `freebsd` subsystem metrics to `pmcd` (`freebsd.h, freebsd.c, disk.c, netif.c`).

## Interface

- `[freebsd.h:LOADAV_INDOM]` — macro / constant definition
- `[freebsd.h:CPU_INDOM]` — macro / constant definition
- `[freebsd.h:DISK_INDOM]` — macro / constant definition
- `[freebsd.h:NETIF_INDOM]` — macro / constant definition
- `[freebsd.h:KERN_IFNET]` — macro / constant definition
- `[freebsd.h:refresh_disk_metrics]` — public declaration
- `[freebsd.h:do_disk_metrics]` — public declaration
- `[freebsd.h:refresh_netif_metrics]` — public declaration
- `[freebsd.h:do_netif_metrics]` — public declaration
- `[freebsd.h:refresh_nusers]` — public declaration
- `[freebsd.h:indomtab]` — `pmdaIndom` descriptor table
- `[freebsd.c:mib_t]` — typedef structure/enum
- `[freebsd.c:freebsd_init]` — public function
- `[freebsd.c:main]` — CLI entry point
- `[freebsd.c:indomtab]` — `pmdaIndom` descriptor table
- `[freebsd.c:metrictab]` — `pmdaMetric` descriptor table
- `[disk.c:refresh_disk_metrics]` — public function
- `[disk.c:do_disk_metrics]` — public function
- `[netif.c:refresh_netif_metrics]` — public function
- `[netif.c:do_netif_metrics]` — public function

## Invariants

- `[freebsd.c:PM_ERR_PMID]` — PCP error boundary check
- `[freebsd.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant
- `[disk.c:PM_ERR_PMID]` — PCP error boundary check
- `[netif.c:PM_ERR_PMID]` — PCP error boundary check

## Side Effects

- `[freebsd.h:write]` — performs local filesystem or procfs/sysfs I/O
- `[freebsd.c:pmdaDSO]` — registers PMDA with PMCD and processes metric fetch/instance PDUs
- `[freebsd.c:pmFetch]` — queries or mutates PCP metric context over PMAPI
- `[freebsd.c:connect]` — performs network / IPC socket I/O
- `[freebsd.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[freebsd.c:system]` — spawns external child processes
- `[disk.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[netif.c:socket]` — performs network / IPC socket I/O
- `[netif.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[netif.c:system]` — spawns external child processes

## Verification

- Run: `cd qa && ./check`

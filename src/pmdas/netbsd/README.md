# netbsd

## Overview

Performance Metrics Domain Agent (PMDA) for `netbsd`, collecting and exporting `netbsd` subsystem metrics to `pmcd` (`netbsd.h, netbsd.c, disk.c, filesys.c`).

## Interface

- `[netbsd.h:LOADAV_INDOM]` — macro / constant definition
- `[netbsd.h:CPU_INDOM]` — macro / constant definition
- `[netbsd.h:DISK_INDOM]` — macro / constant definition
- `[netbsd.h:NETIF_INDOM]` — macro / constant definition
- `[netbsd.h:FILESYS_INDOM]` — macro / constant definition
- `[netbsd.h:refresh_disk_metrics]` — public declaration
- `[netbsd.h:do_disk_metrics]` — public declaration
- `[netbsd.h:refresh_percpu_metrics]` — public declaration
- `[netbsd.h:do_percpu_metrics]` — public declaration
- `[netbsd.h:refresh_netif_metrics]` — public declaration
- `[netbsd.h:do_netif_metrics]` — public declaration
- `[netbsd.h:refresh_filesys_metrics]` — public declaration
- `[netbsd.h:do_filesys_metrics]` — public declaration
- `[netbsd.h:refresh_swap_metrics]` — public declaration
- `[netbsd.h:do_swap_metrics]` — public declaration
- `[netbsd.c:mib_t]` — typedef structure/enum
- `[netbsd.c:netbsd_init]` — public function
- `[netbsd.c:main]` — CLI entry point
- `[netbsd.c:indomtab]` — `pmdaIndom` descriptor table
- `[netbsd.c:metrictab]` — `pmdaMetric` descriptor table

## Invariants

- `[netbsd.c:PM_ERR_PMID]` — PCP error boundary check
- `[netbsd.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant
- `[disk.c:PM_ERR_PMID]` — PCP error boundary check
- `[filesys.c:PM_ERR_PMID]` — PCP error boundary check
- `[netif.c:PM_ERR_PMID]` — PCP error boundary check
- `[percpu.c:PM_ERR_INST]` — PCP error boundary check
- `[swap.c:PM_ERR_PMID]` — PCP error boundary check
- `[vm_uvmexp.c:PM_ERR_AGAIN]` — PCP error boundary check

## Side Effects

- `[netbsd.h:write]` — performs local filesystem or procfs/sysfs I/O
- `[netbsd.c:pmdaDSO]` — registers PMDA with PMCD and processes metric fetch/instance PDUs
- `[netbsd.c:pmFetch]` — queries or mutates PCP metric context over PMAPI
- `[netbsd.c:connect]` — performs network / IPC socket I/O
- `[netbsd.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[netbsd.c:execpages]` — spawns external child processes
- `[disk.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[filesys.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[netif.c:socket]` — performs network / IPC socket I/O
- `[netif.c:write]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

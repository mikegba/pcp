# openbsd

## Overview

Performance Metrics Domain Agent (PMDA) for `openbsd`, collecting and exporting `openbsd` subsystem metrics to `pmcd` (`openbsd.h, openbsd.c, disk.c, filesys.c`).

## Interface

- `[openbsd.h:LOADAV_INDOM]` — macro / constant definition
- `[openbsd.h:CPU_INDOM]` — macro / constant definition
- `[openbsd.h:DISK_INDOM]` — macro / constant definition
- `[openbsd.h:NETIF_INDOM]` — macro / constant definition
- `[openbsd.h:FILESYS_INDOM]` — macro / constant definition
- `[openbsd.h:KERN_IFNET]` — macro / constant definition
- `[openbsd.h:refresh_disk_metrics]` — public declaration
- `[openbsd.h:do_disk_metrics]` — public declaration
- `[openbsd.h:refresh_percpu_metrics]` — public declaration
- `[openbsd.h:do_percpu_metrics]` — public declaration
- `[openbsd.h:refresh_netif_metrics]` — public declaration
- `[openbsd.h:do_netif_metrics]` — public declaration
- `[openbsd.h:refresh_filesys_metrics]` — public declaration
- `[openbsd.h:do_filesys_metrics]` — public declaration
- `[openbsd.h:refresh_swap_metrics]` — public declaration
- `[openbsd.c:mib_t]` — typedef structure/enum
- `[openbsd.c:openbsd_init]` — public function
- `[openbsd.c:main]` — CLI entry point
- `[openbsd.c:indomtab]` — `pmdaIndom` descriptor table
- `[openbsd.c:metrictab]` — `pmdaMetric` descriptor table

## Invariants

- `[openbsd.c:PM_ERR_PMID]` — PCP error boundary check
- `[openbsd.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant
- `[disk.c:PM_ERR_PMID]` — PCP error boundary check
- `[filesys.c:PM_ERR_PMID]` — PCP error boundary check
- `[netif.c:PM_ERR_PMID]` — PCP error boundary check
- `[percpu.c:PM_ERR_INST]` — PCP error boundary check
- `[swap.c:PM_ERR_PMID]` — PCP error boundary check
- `[vm_uvmexp.c:PM_ERR_AGAIN]` — PCP error boundary check

## Side Effects

- `[openbsd.h:write]` — performs local filesystem or procfs/sysfs I/O
- `[openbsd.c:pmdaDSO]` — registers PMDA with PMCD and processes metric fetch/instance PDUs
- `[openbsd.c:pmFetch]` — queries or mutates PCP metric context over PMAPI
- `[openbsd.c:connect]` — performs network / IPC socket I/O
- `[openbsd.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[openbsd.c:system]` — spawns external child processes
- `[disk.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[filesys.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[netif.c:socket]` — performs network / IPC socket I/O
- `[netif.c:write]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

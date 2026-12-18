# darwin

## Overview

Performance Metrics Domain Agent (PMDA) for `darwin`, collecting and exporting `darwin` subsystem metrics to `pmcd` (`apfs.h, cpu.h, cpuload.h, darwin.h`).

## Interface

- `[apfs.h:apfs_container_stat]` — data structure / class definition
- `[apfs.h:apfs_volume_stat]` — data structure / class definition
- `[apfs.h:apfs_stats]` — data structure / class definition
- `[apfs.h:APFS_NAME_MAX]` — macro / constant definition
- `[apfs.h:refresh_apfs]` — public declaration
- `[apfs.h:fetch_apfs]` — public declaration
- `[cpu.h:refresh_cpus]` — public declaration
- `[cpu.h:fetch_cpu]` — public declaration
- `[cpuload.h:refresh_cpuload]` — public declaration
- `[cpuload.h:fetch_cpuload]` — public declaration
- `[darwin.h:MODEL_SIZE]` — macro / constant definition
- `[darwin.h:NFS3_RPC_COUNT]` — macro / constant definition
- `[disk.h:diskstat_t]` — typedef structure/enum
- `[disk.h:diskstats_t]` — typedef structure/enum
- `[disk.h:DEVNAMEMAX]` — macro / constant definition
- `[disk.h:fetch_disk]` — public declaration
- `[filesys.h:refresh_filesys]` — public declaration
- `[filesys.h:fetch_filesys]` — public declaration
- `[gpu.h:gpustat]` — data structure / class definition
- `[gpu.h:gpustats]` — data structure / class definition

## Invariants

- `[apfs.c:PM_ERR_INST]` — PCP error boundary check
- `[cpu.c:PM_ERR_INST]` — PCP error boundary check
- `[cpuload.c:PM_ERR_PMID]` — PCP error boundary check
- `[disk.c:PM_ERR_INST]` — PCP error boundary check
- `[filesys.c:PM_ERR_INST]` — PCP error boundary check
- `[gpu.c:PM_ERR_AGAIN]` — PCP error boundary check
- `[gpu_iokit.c:PM_ERR_AGAIN]` — PCP error boundary check
- `[icmp.c:PM_ERR_PMID]` — PCP error boundary check
- `[ipc.c:PM_ERR_PMID]` — PCP error boundary check
- `[ipv6.c:PM_ERR_PMID]` — PCP error boundary check

## Side Effects

- `[apfs.h:write]` — performs local filesystem or procfs/sysfs I/O
- `[darwin.h:socket]` — performs network / IPC socket I/O
- `[darwin.h:system]` — spawns external child processes
- `[disk.h:write]` — performs local filesystem or procfs/sysfs I/O
- `[ipc.h:socket]` — performs network / IPC socket I/O
- `[ipc.h:system]` — spawns external child processes
- `[sockstat.h:socket]` — performs network / IPC socket I/O
- `[udp.h:socket]` — performs network / IPC socket I/O
- `[vfs.h:open]` — performs local filesystem or procfs/sysfs I/O
- `[vfs.h:system]` — spawns external child processes

## Verification

- Run: `cd qa && ./check`

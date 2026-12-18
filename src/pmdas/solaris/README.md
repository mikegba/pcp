# solaris

## Overview

Performance Metrics Domain Agent (PMDA) for `solaris`, collecting and exporting `solaris` subsystem metrics to `pmcd` (`clusters.h, common.h, netmib2.h, solaris.c`).

## Interface

- `[clusters.h:SCLR_SYSINFO]` — macro / constant definition
- `[clusters.h:SCLR_DISK]` — macro / constant definition
- `[clusters.h:SCLR_NETIF]` — macro / constant definition
- `[clusters.h:SCLR_ZPOOL]` — macro / constant definition
- `[clusters.h:SCLR_ZFS]` — macro / constant definition
- `[clusters.h:SCLR_ZPOOL_PERDISK]` — macro / constant definition
- `[clusters.h:SCLR_NETLINK]` — macro / constant definition
- `[clusters.h:SCLR_FSFLUSH]` — macro / constant definition
- `[clusters.h:SCLR_ARCSTATS]` — macro / constant definition
- `[clusters.h:SCLR_FILESYS]` — macro / constant definition
- `[common.h:method_t]` — typedef structure/enum
- `[common.h:metricdesc_t]` — typedef structure/enum
- `[common.h:fsf_stat_t]` — typedef structure/enum
- `[common.h:DISK_INDOM]` — macro / constant definition
- `[common.h:CPU_INDOM]` — macro / constant definition
- `[common.h:NETIF_INDOM]` — macro / constant definition
- `[common.h:ZPOOL_INDOM]` — macro / constant definition
- `[common.h:ZFS_INDOM]` — macro / constant definition
- `[common.h:ZPOOL_PERDISK_INDOM]` — macro / constant definition
- `[common.h:NETLINK_INDOM]` — macro / constant definition

## Invariants

- `[solaris.c:PM_ERR_INST]` — PCP error boundary check
- `[solaris.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant
- `[data.c:pmdaInit]` — PMDA domain and interface version negotiation invariant
- `[netlink.c:PM_ERR_INST]` — PCP error boundary check
- `[netmib2.c:PM_ERR_APPVERSION]` — PCP error boundary check
- `[sysinfo.c:PM_ERR_INST]` — PCP error boundary check
- `[vnops.c:PM_ERR_INST]` — PCP error boundary check
- `[zfs.c:PM_ERR_INST]` — PCP error boundary check
- `[zpool.c:PM_ERR_INST]` — PCP error boundary check
- `[zpool_perdisk.c:PM_ERR_INST]` — PCP error boundary check

## Side Effects

- `[common.h:write]` — performs local filesystem or procfs/sysfs I/O
- `[netmib2.h:write]` — performs local filesystem or procfs/sysfs I/O
- `[solaris.c:pmdaDSO]` — registers PMDA with PMCD and processes metric fetch/instance PDUs
- `[solaris.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[arcstats.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[data.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[disk.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[kvm.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[netlink.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[netmib2.c:socket]` — performs network / IPC socket I/O

## Verification

- Run: `cd qa && ./check`

# linux_zfs

## Overview

Performance Metrics Domain Agent (PMDA) for `linux_zfs`, collecting and exporting `linux_zfs` subsystem metrics to `pmcd` (`clusters.h, zfs_abdstats.h, zfs_arcstats.h, zfs_dbufstats.h`).

## Interface

- `[clusters.h:ZFS_ARC_CLUST]` — macro / constant definition
- `[clusters.h:ZFS_ABD_CLUST]` — macro / constant definition
- `[clusters.h:ZFS_DBUF_CLUST]` — macro / constant definition
- `[clusters.h:ZFS_DMUTX_CLUST]` — macro / constant definition
- `[clusters.h:ZFS_DNODE_CLUST]` — macro / constant definition
- `[clusters.h:ZFS_FM_CLUST]` — macro / constant definition
- `[clusters.h:ZFS_VDEV_CLUST]` — macro / constant definition
- `[clusters.h:ZFS_XUIO_CLUST]` — macro / constant definition
- `[clusters.h:ZFS_ZFETCH_CLUST]` — macro / constant definition
- `[clusters.h:ZFS_ZIL_CLUST]` — macro / constant definition
- `[clusters.h:ZFS_POOL_CLUST]` — macro / constant definition
- `[zfs_abdstats.h:zfs_abdstats_t]` — typedef structure/enum
- `[zfs_abdstats.h:zfs_abdstats_refresh]` — public declaration
- `[zfs_arcstats.h:zfs_arcstats_t]` — typedef structure/enum
- `[zfs_arcstats.h:zfs_arcstats_refresh]` — public declaration
- `[zfs_dbufstats.h:zfs_dbufstats_t]` — typedef structure/enum
- `[zfs_dbufstats.h:zfs_dbufstats_refresh]` — public declaration
- `[zfs_dmu_tx.h:zfs_dmu_tx_t]` — typedef structure/enum
- `[zfs_dmu_tx.h:zfs_dmu_tx_refresh]` — public declaration
- `[zfs_dnodestats.h:zfs_dnodestats_t]` — typedef structure/enum

## Invariants

- `[pmda.c:PM_ERR_PMID]` — PCP error boundary check
- `[pmda.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant

## Side Effects

- `[pmda.c:pmdaDSO]` — registers PMDA with PMCD and processes metric fetch/instance PDUs
- `[zfs_abdstats.c:fopen]` — performs local filesystem or procfs/sysfs I/O
- `[zfs_arcstats.c:fopen]` — performs local filesystem or procfs/sysfs I/O
- `[zfs_dbufstats.c:fopen]` — performs local filesystem or procfs/sysfs I/O
- `[zfs_dmu_tx.c:fopen]` — performs local filesystem or procfs/sysfs I/O
- `[zfs_dnodestats.c:fopen]` — performs local filesystem or procfs/sysfs I/O
- `[zfs_fmstats.c:fopen]` — performs local filesystem or procfs/sysfs I/O
- `[zfs_pools.c:readdir]` — performs local filesystem or procfs/sysfs I/O
- `[zfs_vdev_cachestats.c:fopen]` — performs local filesystem or procfs/sysfs I/O
- `[zfs_vdev_mirrorstats.c:fopen]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

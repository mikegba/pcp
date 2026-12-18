# btrfs

## Overview

Performance Metrics Domain Agent (PMDA) for `btrfs`, collecting and exporting `btrfs` subsystem metrics to `pmcd` (`btrfs_dev.h, btrfs_fs.h, btrfs_utils.h, clusters.h`).

## Interface

- `[btrfs_dev.h:btrfs_dev_t]` — typedef structure/enum
- `[btrfs_dev.h:btrfs_dev_refresh]` — public declaration
- `[btrfs_fs.h:btrfs_info_t]` — typedef structure/enum
- `[btrfs_fs.h:btrfs_commit_t]` — typedef structure/enum
- `[btrfs_fs.h:btrfs_alloc_t]` — typedef structure/enum
- `[btrfs_fs.h:btrfs_global_rsv_t]` — typedef structure/enum
- `[btrfs_fs.h:btrfs_discard_t]` — typedef structure/enum
- `[btrfs_fs.h:btrfs_fs_t]` — typedef structure/enum
- `[btrfs_fs.h:btrfs_fs_refresh]` — public declaration
- `[btrfs_utils.h:btrfs_read_string]` — public declaration
- `[btrfs_utils.h:btrfs_read_u64]` — public declaration
- `[btrfs_utils.h:btrfs_read_u32]` — public declaration
- `[clusters.h:BTRFS_INFO_CLUST]` — macro / constant definition
- `[clusters.h:BTRFS_COMMIT_CLUST]` — macro / constant definition
- `[clusters.h:BTRFS_ALLOC_DATA_CLUST]` — macro / constant definition
- `[clusters.h:BTRFS_ALLOC_META_CLUST]` — macro / constant definition
- `[clusters.h:BTRFS_ALLOC_SYS_CLUST]` — macro / constant definition
- `[clusters.h:BTRFS_ALLOC_GLOBAL_CLUST]` — macro / constant definition
- `[clusters.h:BTRFS_DEV_CLUST]` — macro / constant definition
- `[clusters.h:BTRFS_DISCARD_CLUST]` — macro / constant definition

## Invariants

- `[btrfs_dev.c:PM_ERR_INST]` — PCP error boundary check
- `[btrfs_fs.c:PM_ERR_INST]` — PCP error boundary check
- `[pmda.c:PM_ERR_INST]` — PCP error boundary check
- `[pmda.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant

## Side Effects

- `[btrfs_dev.c:fopen]` — performs local filesystem or procfs/sysfs I/O
- `[btrfs_fs.c:fopen]` — performs local filesystem or procfs/sysfs I/O
- `[btrfs_fs.c:system]` — spawns external child processes
- `[btrfs_utils.c:fopen]` — performs local filesystem or procfs/sysfs I/O
- `[pmda.c:pmdaDSO]` — registers PMDA with PMCD and processes metric fetch/instance PDUs

## Verification

- Run: `cd qa && ./check`

# linux_xfs

## Overview

Performance Metrics Domain Agent (PMDA) for `linux_xfs`, collecting and exporting `linux_xfs` subsystem metrics to `pmcd` (`clusters.h, filesys.h, indom.h, sysfs_xfs.h`).

## Interface

- `[clusters.h:CLUSTER_XFS]` — macro / constant definition
- `[clusters.h:CLUSTER_XFSBUF]` — macro / constant definition
- `[clusters.h:CLUSTER_PERDEV]` — macro / constant definition
- `[clusters.h:CLUSTER_QUOTA]` — macro / constant definition
- `[clusters.h:MIN_CLUSTER]` — macro / constant definition
- `[clusters.h:NUM_CLUSTERS]` — macro / constant definition
- `[filesys.h:fs_qfilestat_t]` — typedef structure/enum
- `[filesys.h:project_t]` — typedef structure/enum
- `[filesys.h:filesys_t]` — typedef structure/enum
- `[filesys.h:XQM_CMD]` — macro / constant definition
- `[filesys.h:XQM_COMMAND]` — macro / constant definition
- `[filesys.h:XQM_PRJQUOTA]` — macro / constant definition
- `[filesys.h:Q_XGETQUOTA]` — macro / constant definition
- `[filesys.h:Q_XGETQSTAT]` — macro / constant definition
- `[filesys.h:Q_XQUOTASYNC]` — macro / constant definition
- `[filesys.h:XFS_QUOTA_PDQ_ACCT]` — macro / constant definition
- `[filesys.h:XFS_QUOTA_PDQ_ENFD]` — macro / constant definition
- `[filesys.h:FS_QSTAT_VERSION]` — macro / constant definition
- `[filesys.h:refresh_filesys]` — public declaration
- `[filesys.h:scan_filesys_options]` — public declaration

## Invariants

- `[pmda.c:PM_ERR_TYPE]` — PCP error boundary check
- `[pmda.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant

## Side Effects

- `[sysfs_xfs.h:write]` — performs local filesystem or procfs/sysfs I/O
- `[pmda.c:pmdaDSO]` — registers PMDA with PMCD and processes metric fetch/instance PDUs
- `[pmda.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[sysfs_xfs.c:fopen]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

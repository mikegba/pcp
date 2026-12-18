# dm

## Overview

Performance Metrics Domain Agent (PMDA) for `dm`, collecting and exporting `dm` subsystem metrics to `pmcd` (`dmcache.h, dmcrypt.h, dmmultipath.h, dmstats.h`).

## Interface

- `[dmcache.h:cache_stats]` — data structure / class definition
- `[dmcache.h:dm_cache_fetch]` — public declaration
- `[dmcache.h:dm_refresh_cache]` — public declaration
- `[dmcache.h:dm_cache_instance_refresh]` — public declaration
- `[dmcache.h:dm_cache_setup]` — public declaration
- `[dmcrypt.h:crypt_stats]` — data structure / class definition
- `[dmcrypt.h:dm_crypt_fetch]` — public declaration
- `[dmcrypt.h:dm_refresh_crypt]` — public declaration
- `[dmcrypt.h:dm_crypt_instance_refresh]` — public declaration
- `[dmcrypt.h:dm_crypt_setup]` — public declaration
- `[dmmultipath.h:multipath_info]` — data structure / class definition
- `[dmmultipath.h:multipath_path]` — data structure / class definition
- `[dmmultipath.h:multipath_device]` — data structure / class definition
- `[dmmultipath.h:dm_multipath_info_fetch]` — public declaration
- `[dmmultipath.h:dm_multipath_path_fetch]` — public declaration
- `[dmmultipath.h:dm_multipath_device_fetch]` — public declaration
- `[dmmultipath.h:dm_multipath_instance_refresh]` — public declaration
- `[dmmultipath.h:dm_multipath_setup]` — public declaration
- `[dmstats.h:pm_dm_stats_counter]` — data structure / class definition
- `[dmstats.h:pm_dm_histogram]` — data structure / class definition

## Invariants

- `[dmstats.h:PM_ERR_APPVERSION]` — PCP error boundary check
- `[dmcache.c:PM_ERR_PMID]` — PCP error boundary check
- `[dmcrypt.c:PM_ERR_PMID]` — PCP error boundary check
- `[dmmultipath.c:PM_ERR_PMID]` — PCP error boundary check
- `[dmstats.c:PM_ERR_PMID]` — PCP error boundary check
- `[dmthin.c:PM_ERR_PMID]` — PCP error boundary check
- `[pmda.c:PM_ERR_PMID]` — PCP error boundary check
- `[pmda.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant
- `[vdo.c:PM_ERR_APPVERSION]` — PCP error boundary check

## Side Effects

- `[dmcache.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[dmcache.c:system]` — spawns external child processes
- `[dmcache.c:signal]` — installs process signal handlers
- `[dmcrypt.c:system]` — spawns external child processes
- `[dmcrypt.c:signal]` — installs process signal handlers
- `[dmmultipath.c:popen]` — spawns external child processes
- `[dmthin.c:system]` — spawns external child processes
- `[dmthin.c:signal]` — installs process signal handlers
- `[pmda.c:pmdaDSO]` — registers PMDA with PMCD and processes metric fetch/instance PDUs
- `[vdo.c:fopen]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

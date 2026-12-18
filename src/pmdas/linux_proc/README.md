# linux_proc

## Overview

Performance Metrics Domain Agent (PMDA) for `linux_proc`, collecting and exporting `linux_proc` subsystem metrics to `pmcd` (`acct.h, cgroups.h, clusters.h, config.h`).

## Interface

- `[acct.h:acct_header]` — data structure / class definition
- `[acct.h:acct_v3]` — data structure / class definition
- `[acct.h:proc_acct_t]` — typedef structure/enum
- `[acct.h:ACCT_COMM]` — macro / constant definition
- `[acct.h:refresh_acct]` — public declaration
- `[acct.h:acct_fetchCallBack]` — public declaration
- `[acct.h:acct_store]` — public declaration
- `[cgroups.h:cgroup_cpuset_t]` — typedef structure/enum
- `[cgroups.h:cgroup_cputime_t]` — typedef structure/enum
- `[cgroups.h:cgroup_percpuacct_t]` — typedef structure/enum
- `[cgroups.h:cgroup_cpuacct_t]` — typedef structure/enum
- `[cgroups.h:cgroup_cpustat_t]` — typedef structure/enum
- `[cgroups.h:cgroup_cpusched_t]` — typedef structure/enum
- `[cgroups.h:cgroup_memstat_t]` — typedef structure/enum
- `[cgroups.h:cgroup_memory_t]` — typedef structure/enum
- `[cgroups.h:cgroup_netcls_t]` — typedef structure/enum
- `[cgroups.h:device_t]` — typedef structure/enum
- `[cgroups.h:cgroup_blkiops_t]` — typedef structure/enum
- `[cgroups.h:cgroup_blkstats_t]` — typedef structure/enum
- `[cgroups.h:void]` — public declaration

## Invariants

- `[acct.c:PM_ERR_PERMISSION]` — PCP error boundary check
- `[contexts.c:PM_ERR_NOCONTEXT]` — PCP error boundary check
- `[contexts.c:getuid]` — process privilege / identity invariant
- `[delayacct.c:PM_ERR_VALUE]` — PCP error boundary check
- `[pmda.c:PM_ERR_PERMISSION]` — PCP error boundary check
- `[pmda.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant
- `[proc_pid.c:PM_ERR_APPVERSION]` — PCP error boundary check

## Side Effects

- `[acct.h:executed]` — spawns external child processes
- `[acct.h:signal]` — installs process signal handlers
- `[cgroups.h:write]` — performs local filesystem or procfs/sysfs I/O
- `[cgroups.h:system]` — spawns external child processes
- `[help_text.h:open]` — performs local filesystem or procfs/sysfs I/O
- `[help_text.h:system]` — spawns external child processes
- `[help_text.h:signal]` — installs process signal handlers
- `[proc_pid.h:signal]` — installs process signal handlers
- `[acct.c:unlink]` — performs local filesystem or procfs/sysfs I/O
- `[acct.c:fork]` — spawns external child processes

## Verification

- Run: `cd qa && ./check`

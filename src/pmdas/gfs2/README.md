# gfs2

## Overview

Performance Metrics Domain Agent (PMDA) for `gfs2`, collecting and exporting `gfs2` subsystem metrics to `pmcd` (`control.h, ftrace.h, glockfd.h, glocks.h`).

## Interface

- `[control.h:gfs2_control_fetch]` — public declaration
- `[control.h:gfs2_control_set_value]` — public declaration
- `[control.h:gfs2_control_check_value]` — public declaration
- `[ftrace.h:ftrace]` — data structure / class definition
- `[ftrace.h:ftrace_data]` — data structure / class definition
- `[ftrace.h:INITIAL_GLOBAL_MAX_GLOCK_THROUGHPUT]` — macro / constant definition
- `[ftrace.h:ftrace_increase_num_accepted_entries]` — public declaration
- `[ftrace.h:gfs2_ftrace_fetch]` — public declaration
- `[ftrace.h:gfs2_refresh_ftrace_stats]` — public declaration
- `[ftrace.h:ftrace_get_threshold]` — public declaration
- `[ftrace.h:ftrace_set_threshold]` — public declaration
- `[ftrace.h:gfs2_tracepipe_setup]` — public declaration
- `[glockfd.h:glockfd]` — data structure / class definition
- `[glockfd.h:glockfd_per_instance]` — data structure / class definition
- `[glockfd.h:MAX_NUMBER_OF_HOLDERS]` — macro / constant definition
- `[glockfd.h:gfs2_glockfd_fetch]` — public declaration
- `[glockfd.h:gfs2_refresh_glockfd]` — public declaration
- `[glockfd.h:gfs2_per_holder_fetch]` — public declaration
- `[glockfd.h:gfs2_refresh_per_holder]` — public declaration
- `[glocks.h:glocks]` — data structure / class definition

## Invariants

- `[control.c:PM_ERR_PMID]` — PCP error boundary check
- `[ftrace.c:PM_ERR_PMID]` — PCP error boundary check
- `[glockfd.c:PM_ERR_PMID]` — PCP error boundary check
- `[glocks.c:PM_ERR_PMID]` — PCP error boundary check
- `[glstats.c:PM_ERR_PMID]` — PCP error boundary check
- `[latency.c:PM_ERR_PMID]` — PCP error boundary check
- `[pmda.c:PM_ERR_PERMISSION]` — PCP error boundary check
- `[pmda.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant
- `[sbstats.c:PM_ERR_PMID]` — PCP error boundary check
- `[worst_glock.c:PM_ERR_SIGN]` — PCP error boundary check

## Side Effects

- `[control.c:open]` — performs local filesystem or procfs/sysfs I/O
- `[ftrace.c:pmStore]` — queries or mutates PCP metric context over PMAPI
- `[ftrace.c:open]` — performs local filesystem or procfs/sysfs I/O
- `[glockfd.c:fopen]` — performs local filesystem or procfs/sysfs I/O
- `[glocks.c:fopen]` — performs local filesystem or procfs/sysfs I/O
- `[glstats.c:fopen]` — performs local filesystem or procfs/sysfs I/O
- `[pmda.c:pmdaDSO]` — registers PMDA with PMCD and processes metric fetch/instance PDUs
- `[pmda.c:fopen]` — performs local filesystem or procfs/sysfs I/O
- `[sbstats.c:fopen]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

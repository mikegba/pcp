# pmlogreduce

## Overview

PCP archive management and maintenance utility (`pmlogreduce`) operating on `pmlogger` archive volumes (`pmlogreduce.h, pmlogreduce.c, dometric.c, indom.c`).

## Interface

- `[pmlogreduce.h:value_t]` — typedef structure/enum
- `[pmlogreduce.h:indom_t]` — typedef structure/enum
- `[pmlogreduce.h:metric_t]` — typedef structure/enum
- `[pmlogreduce.h:NUM_SEC_PER_DAY]` — macro / constant definition
- `[pmlogreduce.h:V_INIT]` — macro / constant definition
- `[pmlogreduce.h:V_SEEN]` — macro / constant definition
- `[pmlogreduce.h:MODE_NORMAL]` — macro / constant definition
- `[pmlogreduce.h:MODE_REWRITE]` — macro / constant definition
- `[pmlogreduce.h:MODE_SKIP]` — macro / constant definition
- `[pmlogreduce.h:newlabel]` — public declaration
- `[pmlogreduce.h:writelabel]` — public declaration
- `[pmlogreduce.h:newvolume]` — public declaration
- `[pmlogreduce.h:rewrite]` — public declaration
- `[pmlogreduce.h:rewrite_free]` — public declaration
- `[pmlogreduce.h:dometric]` — public declaration
- `[pmlogreduce.c:main]` — CLI entry point
- `[pmlogreduce.c:longopts]` — `pmLongOptions` descriptor table
- `[pmlogreduce.c:opts]` — `pmOptions` descriptor table
- `[dometric.c:dometric]` — public function
- `[indom.c:doindom]` — public function

## Invariants

- `[pmlogreduce.c:pmgetopt_r]` — CLI option validation invariant
- `[pmlogreduce.c:PM_ERR_EOL]` — PCP error boundary check
- `[indom.c:PM_ERR_GENERIC]` — PCP error boundary check
- `[scan.c:PM_ERR_EOL]` — PCP error boundary check

## Side Effects

- `[pmlogreduce.c:pmNewContext]` — queries or mutates PCP metric context over PMAPI
- `[pmlogreduce.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[dometric.c:pmLookupName]` — queries or mutates PCP metric context over PMAPI
- `[logio.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[rewrite.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[scan.c:pmNewContext]` — queries or mutates PCP metric context over PMAPI
- `[scan.c:open]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

# pmlogcheck

## Overview

PCP archive management and maintenance utility (`pmlogcheck`) operating on `pmlogger` archive volumes (`logcheck.h, pmlogcheck.c, pass0.c, pass1.c`).

## Interface

- `[logcheck.h:STS_FATAL]` — macro / constant definition
- `[logcheck.h:STS_WARNING]` — macro / constant definition
- `[logcheck.h:STS_OK]` — macro / constant definition
- `[logcheck.h:STATE_OK]` — macro / constant definition
- `[logcheck.h:STATE_MISSING]` — macro / constant definition
- `[logcheck.h:STATE_BAD]` — macro / constant definition
- `[logcheck.h:pass0]` — public declaration
- `[logcheck.h:pass1]` — public declaration
- `[logcheck.h:pass2]` — public declaration
- `[logcheck.h:pass3]` — public declaration
- `[logcheck.h:prompt]` — public declaration
- `[logcheck.h:try_truncate]` — public declaration
- `[pmlogcheck.c:prompt]` — public function
- `[pmlogcheck.c:try_truncate]` — public function
- `[pmlogcheck.c:main]` — CLI entry point
- `[pmlogcheck.c:longopts]` — `pmLongOptions` descriptor table
- `[pmlogcheck.c:opts]` — `pmOptions` descriptor table
- `[pass0.c:pass0]` — public function
- `[pass1.c:pass1]` — public function
- `[pass2.c:pass2]` — public function

## Invariants

- `[pmlogcheck.c:PM_UNLOCK]` — thread-safety synchronization invariant
- `[pmlogcheck.c:pmGetOptions]` — CLI option validation invariant
- `[pmlogcheck.c:PM_ERR_NOCONTEXT]` — PCP error boundary check
- `[pass3.c:PM_ERR_EOL]` — PCP error boundary check

## Side Effects

- `[pmlogcheck.c:pmNewContext]` — queries or mutates PCP metric context over PMAPI
- `[pmlogcheck.c:open]` — performs local filesystem or procfs/sysfs I/O
- `[pass0.c:open]` — performs local filesystem or procfs/sysfs I/O
- `[pass1.c:open]` — performs local filesystem or procfs/sysfs I/O
- `[pass3.c:pmFetch]` — queries or mutates PCP metric context over PMAPI

## Verification

- Run: `cd qa && ./check`

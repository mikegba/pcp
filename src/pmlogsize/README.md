# pmlogsize

## Overview

PCP archive management and maintenance utility (`pmlogsize`) operating on `pmlogger` archive volumes (`logsize.h, index.c, pmlogsize.c, data.c`).

## Interface

- `[logsize.h:do_index]` — public declaration
- `[logsize.h:do_meta]` — public declaration
- `[logsize.h:do_data]` — public declaration
- `[index.c:do_index]` — public function
- `[pmlogsize.c:main]` — CLI entry point
- `[pmlogsize.c:longopts]` — `pmLongOptions` descriptor table
- `[pmlogsize.c:opts]` — `pmOptions` descriptor table
- `[data.c:metric_t]` — typedef structure/enum
- `[data.c:do_data]` — public function
- `[meta.c:inst_t]` — typedef structure/enum
- `[meta.c:indom_t]` — typedef structure/enum
- `[meta.c:do_meta]` — public function

## Invariants

- `[pmlogsize.c:pmGetOptions]` — CLI option validation invariant
- `[data.c:PM_UNLOCK]` — thread-safety synchronization invariant

## Side Effects

- `[pmlogsize.c:open]` — performs local filesystem or procfs/sysfs I/O
- `[data.c:pmNewContext]` — queries or mutates PCP metric context over PMAPI
- `[data.c:__pmDecodeResult_ctx]` — performs network / IPC socket I/O

## Verification

- Run: `cd qa && ./check`

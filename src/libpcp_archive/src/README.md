# src

## Overview

Core implementation module (`src/libpcp_archive/src`) for `libpcp_archive`, providing PCP library routines (`indom.c, io.c`).

## Interface

- `[indom.c:indom_ctl]` — typedef structure/enum
- `[indom.c:pmaSortInDom]` — public function
- `[indom.c:pmaSameInDom]` — public function
- `[indom.c:pmaDeltaInDom]` — public function
- `[indom.c:pmaUndeltaInDom]` — public function
- `[indom.c:pmaTryDeltaInDom]` — public function
- `[io.c:pmaGetLog]` — public function
- `[io.c:pmaPutLog]` — public function
- `[io.c:pmaRewriteMeta]` — public function

## Invariants

- `[io.c:assert]` — runtime assertion invariant
- `[io.c:PM_ERR_EOL]` — PCP error boundary check

## Side Effects

- `[indom.c:pmNewContext]` — queries or mutates PCP metric context over PMAPI
- `[io.c:write]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

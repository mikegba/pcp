# pmloglabel

## Overview

PCP archive management and maintenance utility (`pmloglabel`) operating on `pmlogger` archive volumes (`pmloglabel.c`).

## Interface

- `[pmloglabel.c:verify_label]` — public function
- `[pmloglabel.c:compare_golden]` — public function
- `[pmloglabel.c:main]` — CLI entry point
- `[pmloglabel.c:longopts]` — `pmLongOptions` descriptor table
- `[pmloglabel.c:opts]` — `pmOptions` descriptor table

## Invariants

- `[pmloglabel.c:pmgetopt_r]` — CLI option validation invariant

## Side Effects

- `[pmloglabel.c:pmNewContext]` — queries or mutates PCP metric context over PMAPI
- `[pmloglabel.c:write]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

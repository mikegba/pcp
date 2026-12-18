# src

## Overview

Core implementation of the `pmie` Performance Metrics Inference Engine for rule-based automated monitoring and actions (`pmie.c, eval.c, syntax.c, pragmatics.c`).

## Interface

- `[act.h:aux_action]` — typedef structure/enum
- `[andor.h:cndOr_n_n]` — public declaration
- `[andor.h:cndOr_1_n]` — public declaration
- `[andor.h:cndOr_n_1]` — public declaration
- `[andor.h:cndOr_1_1]` — public declaration
- `[andor.h:cndAnd_n_n]` — public declaration
- `[andor.h:cndAnd_1_n]` — public declaration
- `[andor.h:cndAnd_n_1]` — public declaration
- `[andor.h:cndAnd_1_1]` — public declaration
- `[dstruct.h:Sample]` — typedef structure/enum
- `[dstruct.h:Expr]` — typedef structure/enum
- `[dstruct.h:Metric]` — typedef structure/enum
- `[dstruct.h:Profile]` — typedef structure/enum
- `[dstruct.h:Fetch]` — typedef structure/enum
- `[dstruct.h:Host]` — typedef structure/enum
- `[dstruct.h:Task]` — typedef structure/enum
- `[dstruct.h:Archive]` — typedef structure/enum
- `[dstruct.h:B_FALSE]` — macro / constant definition
- `[dstruct.h:B_TRUE]` — macro / constant definition
- `[dstruct.h:B_UNKNOWN]` — macro / constant definition

## Invariants

- `[pmie.c:pmGetOptions]` — CLI option validation invariant
- `[pragmatics.c:PM_ERR_PERMISSION]` — PCP error boundary check
- `[show.c:assert]` — runtime assertion invariant

## Side Effects

- `[act.h:write]` — performs local filesystem or procfs/sysfs I/O
- `[andor.h:write]` — performs local filesystem or procfs/sysfs I/O
- `[dstruct.h:executed]` — spawns external child processes
- `[eval.h:write]` — performs local filesystem or procfs/sysfs I/O
- `[fun.h:write]` — performs local filesystem or procfs/sysfs I/O
- `[lexicon.h:write]` — performs local filesystem or procfs/sysfs I/O
- `[pragmatics.h:write]` — performs local filesystem or procfs/sysfs I/O
- `[pragmatics.h:execute]` — spawns external child processes
- `[show.h:write]` — performs local filesystem or procfs/sysfs I/O
- `[stomp.h:connect]` — performs network / IPC socket I/O

## Verification

- Run: `cd qa && ./check`

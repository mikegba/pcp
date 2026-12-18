# pmlogrewrite

## Overview

PCP archive management and maintenance utility (`pmlogrewrite`) operating on `pmlogger` archive volumes (`logger.h, pmlogrewrite.c, indom.c, label.c`).

## Interface

- `[logger.h:global_t]` — typedef structure/enum
- `[logger.h:indomspec_t]` — typedef structure/enum
- `[logger.h:value_change_t]` — typedef structure/enum
- `[logger.h:metricspec_t]` — typedef structure/enum
- `[logger.h:textspec_t]` — typedef structure/enum
- `[logger.h:labelspec_t]` — typedef structure/enum
- `[logger.h:inarch_t]` — typedef structure/enum
- `[logger.h:outarch_t]` — typedef structure/enum
- `[logger.h:GLOBAL_CHANGE_TIME]` — macro / constant definition
- `[logger.h:GLOBAL_CHANGE_HOSTNAME]` — macro / constant definition
- `[logger.h:GLOBAL_CHANGE_TIMEZONE]` — macro / constant definition
- `[logger.h:GLOBAL_CHANGE_ZONEINFO]` — macro / constant definition
- `[logger.h:yyerror]` — public declaration
- `[logger.h:yywarn]` — public declaration
- `[logger.h:yysemantic]` — public declaration
- `[pmlogrewrite.c:newvolume]` — public function
- `[pmlogrewrite.c:writelabel]` — public function
- `[pmlogrewrite.c:parseargs]` — public function
- `[pmlogrewrite.c:SemStr]` — public function
- `[pmlogrewrite.c:open_input]` — public function

## Invariants

- `[pmlogrewrite.c:PM_UNLOCK]` — thread-safety synchronization invariant
- `[pmlogrewrite.c:assert]` — runtime assertion invariant
- `[pmlogrewrite.c:pmgetopt_r]` — CLI option validation invariant
- `[pmlogrewrite.c:PM_ERR_EOL]` — PCP error boundary check
- `[indom.c:assert]` — runtime assertion invariant
- `[label.c:assert]` — runtime assertion invariant
- `[result.c:assert]` — runtime assertion invariant
- `[util.c:PM_ERR_GENERIC]` — PCP error boundary check

## Side Effects

- `[pmlogrewrite.c:pmNewContext]` — queries or mutates PCP metric context over PMAPI
- `[pmlogrewrite.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[indom.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[label.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[metric.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[result.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[text.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[util.c:readdir]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

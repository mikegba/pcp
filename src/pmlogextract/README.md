# pmlogextract

## Overview

PCP archive management and maintenance utility (`pmlogextract`) operating on `pmlogger` archive volumes (`logger.h, pmlogextract.c, error.c, metriclist.c`).

## Interface

- `[logger.h:reclist_t]` — typedef structure/enum
- `[logger.h:inarch_t]` — typedef structure/enum
- `[logger.h:mlist_t]` — typedef structure/enum
- `[logger.h:rlist_t]` — typedef structure/enum
- `[logger.h:LOG]` — macro / constant definition
- `[logger.h:META]` — macro / constant definition
- `[logger.h:GLOBAL]` — macro / constant definition
- `[logger.h:INSPEC]` — macro / constant definition
- `[logger.h:yyerror]` — public declaration
- `[logger.h:yywarn]` — public declaration
- `[logger.h:yylex]` — public declaration
- `[logger.h:yyparse]` — public declaration
- `[logger.h:dometric]` — public declaration
- `[logger.h:insertresult]` — public declaration
- `[logger.h:searchmlist]` — public declaration
- `[pmlogextract.c:dump_state]` — public function
- `[pmlogextract.c:printmetricnames]` — public function
- `[pmlogextract.c:matchnames]` — public function
- `[pmlogextract.c:printsem]` — public function
- `[pmlogextract.c:abandon_extract]` — public function

## Invariants

- `[pmlogextract.c:PM_UNLOCK]` — thread-safety synchronization invariant
- `[pmlogextract.c:assert]` — runtime assertion invariant
- `[pmlogextract.c:pmgetopt_r]` — CLI option validation invariant
- `[pmlogextract.c:PM_ERR_NODATA]` — PCP error boundary check

## Side Effects

- `[logger.h:write]` — performs local filesystem or procfs/sysfs I/O
- `[pmlogextract.c:pmNewContext]` — queries or mutates PCP metric context over PMAPI
- `[pmlogextract.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[error.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[metriclist.c:write]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

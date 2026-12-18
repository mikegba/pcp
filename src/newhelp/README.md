# newhelp

## Overview

Performance metrics help text compiler (`newhelp`) and validator (`chkhelp`), building indexed help tables and optional SQLite full-text search databases (`search_sqlite.h, newhelp.c, chkhelp.c`).

## Interface

- `[search_sqlite.h:SEARCH_DOC_METRIC]` — macro / constant definition
- `[search_sqlite.h:SEARCH_DOC_INDOM]` — macro / constant definition
- `[search_sqlite.h:SEARCH_DOC_INST]` — macro / constant definition
- `[search_sqlite.h:search_sqlite_open]` — public declaration
- `[search_sqlite.h:search_sqlite_add]` — public declaration
- `[search_sqlite.h:search_sqlite_close]` — public declaration
- `[newhelp.c:help_idx_t]` — typedef structure/enum
- `[newhelp.c:main]` — CLI entry point
- `[newhelp.c:longopts]` — `pmLongOptions` descriptor table
- `[newhelp.c:opts]` — `pmOptions` descriptor table
- `[chkhelp.c:help_idx_t]` — typedef structure/enum
- `[chkhelp.c:help_t]` — typedef structure/enum
- `[chkhelp.c:dometric]` — public function
- `[chkhelp.c:main]` — CLI entry point
- `[search_sqlite.c:search_sqlite_open]` — public function
- `[search_sqlite.c:search_sqlite_add]` — public function
- `[search_sqlite.c:search_sqlite_close]` — public function
- `[search_sqlite_stub.c:search_sqlite_open]` — public function
- `[search_sqlite_stub.c:search_sqlite_add]` — public function
- `[search_sqlite_stub.c:search_sqlite_close]` — public function

## Invariants

- `[newhelp.c:pmgetopt_r]` — CLI option validation invariant
- `[chkhelp.c:getopt]` — CLI option validation invariant

## Side Effects

- `[newhelp.c:pmLookupName]` — queries or mutates PCP metric context over PMAPI
- `[newhelp.c:fwrite]` — performs local filesystem or procfs/sysfs I/O
- `[chkhelp.c:pmLookupName]` — queries or mutates PCP metric context over PMAPI
- `[chkhelp.c:open]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

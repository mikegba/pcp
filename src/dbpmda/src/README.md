# src

## Overview

Interactive PMDA debugger (`dbpmda`) for exercising DSO and daemon PMDAs over PMAPI/PDU interfaces without `pmcd` (`dbpmda.c, dso.c, pmda.c`).

## Interface

- `[dbpmda.h:param_t]` — typedef structure/enum
- `[dbpmda.h:NO_CONN]` — macro / constant definition
- `[dbpmda.h:CONN_DSO]` — macro / constant definition
- `[dbpmda.h:CONN_DAEMON]` — macro / constant definition
- `[dbpmda.h:HELP_USAGE]` — macro / constant definition
- `[dbpmda.h:HELP_FULL]` — macro / constant definition
- `[dbpmda.h:lastinput]` — public declaration
- `[dbpmda.h:yyerror]` — public declaration
- `[dbpmda.h:yywarn]` — public declaration
- `[dbpmda.h:yywrap]` — public declaration
- `[dbpmda.h:yylex]` — public declaration
- `[dbpmda.h:markpos]` — public declaration
- `[dbpmda.h:locateError]` — public declaration
- `[dbpmda.h:setup_context]` — public declaration
- `[dbpmda.h:reset_profile]` — public declaration
- `[lex.h:twodot_num]` — typedef structure/enum
- `[lex.h:threedot_num]` — typedef structure/enum
- `[dbpmda.c:main]` — CLI entry point
- `[dbpmda.c:longopts]` — `pmLongOptions` descriptor table
- `[dbpmda.c:opts]` — `pmOptions` descriptor table

## Invariants

- `[dbpmda.c:pmgetopt_r]` — CLI option validation invariant
- `[dso.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant
- `[pmda.c:PM_ERR_NOTCONN]` — PCP error boundary check
- `[util.c:PM_UNLOCK]` — thread-safety synchronization invariant
- `[util.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant

## Side Effects

- `[lex.h:write]` — performs local filesystem or procfs/sysfs I/O
- `[pmda.c:socket]` — performs network / IPC socket I/O
- `[pmda.c:__pmProcessCreate]` — spawns external child processes
- `[util.c:pmNewContext]` — queries or mutates PCP metric context over PMAPI
- `[util.c:socket]` — performs network / IPC socket I/O
- `[util.c:open]` — performs local filesystem or procfs/sysfs I/O
- `[util.c:system]` — spawns external child processes

## Verification

- Run: `cd qa && ./check`

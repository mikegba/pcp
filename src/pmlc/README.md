# pmlc

## Overview

Performance Co-Pilot daemon/client component (`pmlc`) implemented in `pmlc.h, pmlc.c, actions.c, util.c`.

## Interface

- `[pmlc.h:indom_t]` — typedef structure/enum
- `[pmlc.h:status]` — typedef structure/enum
- `[pmlc.h:GLOBAL]` — macro / constant definition
- `[pmlc.h:INSPEC]` — macro / constant definition
- `[pmlc.h:INSPECLIST]` — macro / constant definition
- `[pmlc.h:TZ_LOCAL]` — macro / constant definition
- `[pmlc.h:TZ_LOGGER]` — macro / constant definition
- `[pmlc.h:TZ_OTHER]` — macro / constant definition
- `[pmlc.h:yyerror]` — public declaration
- `[pmlc.h:yywarn]` — public declaration
- `[pmlc.h:yywrap]` — public declaration
- `[pmlc.h:yylex]` — public declaration
- `[pmlc.h:skipAhead]` — public declaration
- `[pmlc.h:yyparse]` — public declaration
- `[pmlc.h:beginmetrics]` — public declaration
- `[pmlc.c:main]` — CLI entry point
- `[pmlc.c:longopts]` — `pmLongOptions` descriptor table
- `[pmlc.c:opts]` — `pmOptions` descriptor table
- `[actions.c:ConnectPMCD]` — public function
- `[actions.c:ConnectLogger]` — public function

## Invariants

- `[pmlc.c:pmGetOptions]` — CLI option validation invariant
- `[actions.c:PM_ERR_IPC]` — PCP error boundary check
- `[util.c:PM_ERR_PMID]` — PCP error boundary check

## Side Effects

- `[pmlc.c:connect]` — performs network / IPC socket I/O
- `[actions.c:pmNewContext]` — queries or mutates PCP metric context over PMAPI
- `[actions.c:__pmSendLogRequest]` — performs network / IPC socket I/O
- `[util.c:pmLookupName]` — queries or mutates PCP metric context over PMAPI

## Verification

- Run: `cd qa && ./check`

# pmval

## Overview

Performance Co-Pilot daemon/client component (`pmval`) implemented in `pmval.h, pmval.c, event.c`.

## Interface

- `[pmval.h:InstPair]` — typedef structure/enum
- `[pmval.h:DescHash]` — typedef structure/enum
- `[pmval.h:Context]` — typedef structure/enum
- `[pmval.h:PMAPI_VERSION]` — macro / constant definition
- `[pmval.h:printevents]` — public declaration
- `[pmval.c:printreal]` — public function
- `[pmval.c:main]` — CLI entry point
- `[pmval.c:longopts]` — `pmLongOptions` descriptor table
- `[pmval.c:opts]` — `pmOptions` descriptor table
- `[event.c:printevents]` — public function

## Invariants

- `[pmval.c:pmGetOptions]` — CLI option validation invariant
- `[pmval.c:PM_ERR_EOL]` — PCP error boundary check

## Side Effects

- `[pmval.c:pmLookupName]` — queries or mutates PCP metric context over PMAPI
- `[pmval.c:connect]` — performs network / IPC socket I/O
- `[pmval.c:open]` — performs local filesystem or procfs/sysfs I/O
- `[event.c:pmLookupName]` — queries or mutates PCP metric context over PMAPI

## Verification

- Run: `cd qa && ./check`

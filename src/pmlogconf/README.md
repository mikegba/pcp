# pmlogconf

## Overview

PCP archive management and maintenance utility (`pmlogconf`) operating on `pmlogger` archive volumes (`pmlogconf.h, util.h, pmlogconf.c, pmrepconf.c`).

## Interface

- `[pmlogconf.h:group_t]` — typedef structure/enum
- `[pmlogconf.h:pmlogconf]` — public declaration
- `[pmlogconf.h:pmrepconf]` — public declaration
- `[pmlogconf.h:pmapi_setup]` — public declaration
- `[pmlogconf.h:group_dircheck]` — public declaration
- `[pmlogconf.h:resize_groups]` — public declaration
- `[pmlogconf.h:parse_groupfile]` — public declaration
- `[pmlogconf.h:parse_group]` — public declaration
- `[pmlogconf.h:parse_groups]` — public declaration
- `[pmlogconf.h:evaluate_group]` — public declaration
- `[pmlogconf.h:group_setup]` — public declaration
- `[pmlogconf.h:setup_groups]` — public declaration
- `[pmlogconf.h:fetch_groups]` — public declaration
- `[pmlogconf.h:update_groups]` — public declaration
- `[pmlogconf.h:evaluate_state]` — public declaration
- `[util.h:AVAILABLE]` — macro / constant definition
- `[util.h:AVAILABLE_LEN]` — macro / constant definition
- `[util.h:INCLUDE]` — macro / constant definition
- `[util.h:INCLUDE_LEN]` — macro / constant definition
- `[util.h:EXCLUDE]` — macro / constant definition

## Invariants

- `[pmlogconf.c:pmGetOptions]` — CLI option validation invariant
- `[pmrepconf.c:pmGetOptions]` — CLI option validation invariant

## Side Effects

- `[pmlogconf.c:pmLookupName]` — queries or mutates PCP metric context over PMAPI
- `[pmlogconf.c:connect]` — performs network / IPC socket I/O
- `[pmlogconf.c:fopen]` — performs local filesystem or procfs/sysfs I/O
- `[pmlogconf.c:execute]` — spawns external child processes
- `[pmlogconf.c:__pmSetSignalHandler]` — installs process signal handlers
- `[pmrepconf.c:rename]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

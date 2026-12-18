# pmclient

## Overview

Performance Co-Pilot daemon/client component (`pmclient`) implemented in `pmclient.c, pmclient_fg.c`.

## Interface

- `[pmclient.c:info_t]` — typedef structure/enum
- `[pmclient.c:timespec_sleep]` — public function
- `[pmclient.c:main]` — CLI entry point
- `[pmclient.c:longopts]` — `pmLongOptions` descriptor table
- `[pmclient.c:opts]` — `pmOptions` descriptor table
- `[pmclient_fg.c:info_t]` — typedef structure/enum
- `[pmclient_fg.c:timespec_sleep]` — public function
- `[pmclient_fg.c:main]` — CLI entry point
- `[pmclient_fg.c:longopts]` — `pmLongOptions` descriptor table
- `[pmclient_fg.c:opts]` — `pmOptions` descriptor table

## Invariants

- `[pmclient.c:pmGetOptions]` — CLI option validation invariant
- `[pmclient_fg.c:pmGetOptions]` — CLI option validation invariant

## Side Effects

- `[pmclient.c:pmLookupName]` — queries or mutates PCP metric context over PMAPI
- `[pmclient.c:connect]` — performs network / IPC socket I/O
- `[pmclient.c:open]` — performs local filesystem or procfs/sysfs I/O
- `[pmclient_fg.c:connect]` — performs network / IPC socket I/O
- `[pmclient_fg.c:open]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

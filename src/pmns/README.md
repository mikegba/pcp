# pmns

## Overview

Performance Co-Pilot daemon/client component (`pmns`) implemented in `pmnsutil.h, pmnsdel.c, pmnsmerge.c, pmnsutil.c`.

## Interface

- `[pmnsutil.h:pmns_traverse]` — public declaration
- `[pmnsutil.h:pmns_output]` — public declaration
- `[pmnsdel.c:main]` — CLI entry point
- `[pmnsdel.c:longopts]` — `pmLongOptions` descriptor table
- `[pmnsdel.c:opts]` — `pmOptions` descriptor table
- `[pmnsmerge.c:datestamp_t]` — typedef structure/enum
- `[pmnsmerge.c:main]` — CLI entry point
- `[pmnsmerge.c:longopts]` — `pmLongOptions` descriptor table
- `[pmnsmerge.c:opts]` — `pmOptions` descriptor table
- `[pmnsutil.c:pmns_traverse]` — public function
- `[pmnsutil.c:pmns_output]` — public function

## Invariants

- `[pmnsdel.c:pmgetopt_r]` — CLI option validation invariant
- `[pmnsmerge.c:pmgetopt_r]` — CLI option validation invariant

## Side Effects

- `[pmnsutil.h:write]` — performs local filesystem or procfs/sysfs I/O
- `[pmnsdel.c:connect]` — performs network / IPC socket I/O
- `[pmnsdel.c:fopen]` — performs local filesystem or procfs/sysfs I/O
- `[pmnsdel.c:__pmSetSignalHandler]` — installs process signal handlers
- `[pmnsmerge.c:fopen]` — performs local filesystem or procfs/sysfs I/O
- `[pmnsmerge.c:__pmSetSignalHandler]` — installs process signal handlers
- `[pmnsutil.c:write]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

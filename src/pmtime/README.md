# pmtime

## Overview

Performance Co-Pilot daemon/client component (`pmtime`) implemented in `aboutdialog.h, console.h, pmtime.h, pmtimearch.h`.

## Interface

- `[aboutdialog.h:AboutDialog]` — data structure / class definition
- `[console.h:Console]` — data structure / class definition
- `[pmtime.h:PmTime]` — data structure / class definition
- `[pmtime.h:DebugOptions]` — typedef structure/enum
- `[pmtimearch.h:PmTimeArch]` — data structure / class definition
- `[pmtimelive.h:PmTimeLive]` — data structure / class definition
- `[seealsodialog.h:SeeAlsoDialog]` — data structure / class definition
- `[showboundsdialog.h:ShowBounds]` — data structure / class definition
- `[timelord.h:TimeClient]` — data structure / class definition
- `[timelord.h:TimeLord]` — data structure / class definition
- `[timelord.h:State]` — typedef structure/enum
- `[timezone.h:TimeZone]` — data structure / class definition
- `[main.cpp:main]` — CLI entry point
- `[main.cpp:opts]` — `pmOptions` descriptor table
- `[main.cpp:longopts]` — `pmLongOptions` descriptor table
- `[pmtimearch.cpp:ArchIconStateMap]` — typedef structure/enum
- `[pmtimelive.cpp:LiveIconStateMap]` — typedef structure/enum
- `[timelord.cpp:stateString]` — module function

## Invariants

- `[main.cpp:pmGetOptions]` — CLI option validation invariant

## Side Effects

- `[timelord.h:socket]` — performs network / IPC socket I/O
- `[main.cpp:listen]` — performs network / IPC socket I/O
- `[main.cpp:write]` — performs local filesystem or procfs/sysfs I/O
- `[pmtime.cpp:open]` — performs local filesystem or procfs/sysfs I/O
- `[aboutdialog.cpp:connect]` — performs network / IPC socket I/O
- `[pmtimearch.cpp:connect]` — performs network / IPC socket I/O
- `[pmtimearch.cpp:signal]` — installs process signal handlers
- `[pmtimelive.cpp:connect]` — performs network / IPC socket I/O
- `[seealsodialog.cpp:connect]` — performs network / IPC socket I/O
- `[timelord.cpp:socket]` — performs network / IPC socket I/O

## Verification

- Run: `cd qa && ./check`

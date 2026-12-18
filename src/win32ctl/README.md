# win32ctl

## Overview

Intermediate blueprint grouping `src/win32ctl` subdirectories (eventlog, include, services, setevent) within Performance Co-Pilot.

## Subdirectories & Boundaries

- `eventlog`: [`./eventlog/README.md`](./eventlog/README.md) - Windows Event Log helper utility (`pcp-eventlog`) for recording PCP daemon messages to the Windows application event log (`pcp-eventlog.c`).
- `include`: [`./include/README.md`](./include/README.md) - MinGW-w64 compatibility headers for Windows PDH, Event Tracing for Windows (ETW), and Windows Event Log APIs (`pdh.h, evntrace.h, winevt.h`).
- `services`: [`./services/README.md`](./services/README.md) - Windows Service Control Manager wrapper (`pcp-services`) managing `pmcd`, `pmlogger`, `pmie`, and `pmproxy` lifecycle on Windows (`pcp-services.c`).
- `setevent`: [`./setevent/README.md`](./setevent/README.md) - Windows utility (`pcp-setevent`) for signaling named Win32 events to control PCP daemons (`pcp-setevent.c`).

## Interface

- From `./eventlog/`: `[pcp-eventlog.c:posix2win32]` — public function
- From `./eventlog/`: `[pcp-eventlog.c:append]` — public function
- From `./eventlog/`: `[pcp-eventlog.c:main]` — CLI entry point
- From `./include/`: `[_mingw_unicode.h:_INC_CRT_UNICODE_MACROS]` — macro / constant definition
- From `./include/`: `[_mingw_unicode.h:__MINGW_NAME_AW]` — macro / constant definition
- From `./include/`: `[_mingw_unicode.h:__MINGW_NAME_AW_EXT]` — macro / constant definition
- From `./services/`: `[pcp-services.c:PCPSERVICE]` — typedef structure/enum
- From `./services/`: `[pcp-services.c:pcpScript]` — public function
- From `./services/`: `[pcp-services.c:pcpSetServiceState]` — public function
- From `./setevent/`: `[pcp-setevent.c:atosig]` — public function
- From `./setevent/`: `[pcp-setevent.c:main]` — CLI entry point

## Invariants

- From `./eventlog/`: `[pcp-eventlog.c:getopt]` — CLI option validation invariant

## Side Effects

- From `./eventlog/`: `[pcp-eventlog.c:write]` — performs local filesystem or procfs/sysfs I/O
- From `./include/`: `[winevt.h:system]` — spawns external child processes
- From `./services/`: `[pcp-services.c:system]` — spawns external child processes

## Verification

- Run: `cd qa && ./check`

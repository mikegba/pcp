# eventlog

## Overview

Windows Event Log helper utility (`pcp-eventlog`) for recording PCP daemon messages to the Windows application event log (`pcp-eventlog.c`).

## Interface

- `[pcp-eventlog.c:posix2win32]` — public function
- `[pcp-eventlog.c:append]` — public function
- `[pcp-eventlog.c:main]` — CLI entry point

## Invariants

- `[pcp-eventlog.c:getopt]` — CLI option validation invariant

## Side Effects

- `[pcp-eventlog.c:write]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

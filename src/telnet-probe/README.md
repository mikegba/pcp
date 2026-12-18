# telnet-probe

## Overview

PCP component `src/telnet-probe`: Lightweight telnet clone for shping and espping PMDAs. (`telnet-probe.c`).

## Interface

- `[telnet-probe.c:main]` — CLI entry point
- `[telnet-probe.c:longopts]` — `pmLongOptions` descriptor table
- `[telnet-probe.c:opts]` — `pmOptions` descriptor table

## Invariants

- `[telnet-probe.c:pmGetOptions]` — CLI option validation invariant

## Side Effects

- `[telnet-probe.c:connect]` — performs network / IPC socket I/O
- `[telnet-probe.c:write]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

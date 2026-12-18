# trace

## Overview

Performance Metrics Domain Agent (PMDA) for `trace`, collecting and exporting `trace` subsystem metrics to `pmcd` (`Makefile.proto, app1.c, app2.c, app3.c`).

## Interface

- `[app1.c:main]` — CLI entry point
- `[app2.c:main]` — CLI entry point
- `[app3.c:main]` — CLI entry point
- `[fapp1.f:fapp1]` — Fortran program/subroutine
- `[japp1.java:japp1]` — Java class/method
- `[japp1.java:main]` — Java class/method
- `[stub.c:pmtracebegin]` — public function
- `[stub.c:pmtraceend]` — public function
- `[stub.c:pmtraceabort]` — public function
- `[stub.c:pmtraceobs]` — public function
- `[stub.c:pmtracecounter]` — public function
- `[stub.c:pmtracepoint]` — public function
- `[stub.c:pmtracestate]` — public function
- `[stub.c:pmtraceerrstr]` — public function
- `src`: [`./src/README.md`](./src/README.md) - Submodule `src` for the `trace` PMDA (`client.h, comms.h, data.h, client.c`).

## Invariants

- None

## Side Effects

- `[app1.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[app2.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[app3.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[fapp1.f:pmtrace]` — emits trace points to trace PMDA
- `[japp1.java:pmtrace]` — emits trace points to trace PMDA
- `[stub.c:connect]` — performs network / IPC socket I/O

## Verification

- Run: `cd qa && ./check`

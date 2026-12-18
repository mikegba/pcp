# summary

## Overview

Performance Metrics Domain Agent (PMDA) for `summary`, collecting and exporting `summary` subsystem metrics to `pmcd` (`summary.h, summary.c, mainloop.c, pmda.c`).

## Interface

- `[summary.h:meta_t]` — typedef structure/enum
- `[summary.h:summaryMainLoop]` — public declaration
- `[summary.h:mainLoopFreeResultCallback]` — public declaration
- `[summary.h:service_client]` — public declaration
- `[summary.c:service_client]` — public function
- `[summary.c:summary_init]` — public function
- `[summary.c:summary_done]` — public function
- `[mainloop.c:mainLoopFreeResultCallback]` — public function
- `[mainloop.c:summaryMainLoop]` — public function
- `[pmda.c:main]` — CLI entry point

## Invariants

- `[summary.h:pmdaInterface]` — PMDA domain and interface version negotiation invariant
- `[summary.c:PM_ERR_AGAIN]` — PCP error boundary check
- `[summary.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant
- `[mainloop.c:PM_ERR_NYI]` — PCP error boundary check
- `[mainloop.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant
- `[pmda.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant

## Side Effects

- `[summary.c:__pmDecodeDesc]` — performs network / IPC socket I/O
- `[summary.c:signal]` — installs process signal handlers
- `[mainloop.c:__pmDecodeProfile]` — performs network / IPC socket I/O
- `[pmda.c:pmdaDaemon]` — registers PMDA with PMCD and processes metric fetch/instance PDUs
- `[pmda.c:connect]` — performs network / IPC socket I/O
- `[pmda.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[pmda.c:fork]` — spawns external child processes

## Verification

- Run: `cd qa && ./check`

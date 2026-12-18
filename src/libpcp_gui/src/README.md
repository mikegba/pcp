# src

## Overview

Core implementation module (`src/libpcp_gui/src`) for `libpcp_gui`, providing PCP library routines (`record.c, timeclient.c, timestate.c`).

## Interface

- `[record.c:record_t]` — typedef structure/enum
- `[record.c:pmRecordSetup]` — public function
- `[record.c:pmRecordAddHost]` — public function
- `[record.c:pmRecordControl]` — public function
- `[timeclient.c:pmTimeConnect]` — public function
- `[timeclient.c:pmTimeDisconnect]` — public function
- `[timeclient.c:pmTimeSendAck]` — public function
- `[timeclient.c:pmTimeShowDialog]` — public function
- `[timeclient.c:pmTimeRecv]` — public function
- `[timestate.c:pmTimeStateMode]` — public function
- `[timestate.c:pmTimeStateSetup]` — public function
- `[timestate.c:pmTimeStateBounds]` — public function
- `[timestate.c:pmTimeStateAck]` — public function
- `[timestate.c:pmTimeStateVector]` — public function

## Invariants

- `[record.c:PM_ERR_IPC]` — PCP error boundary check
- `[timeclient.c:PM_ERR_IPC]` — PCP error boundary check

## Side Effects

- `[record.c:unlink]` — performs local filesystem or procfs/sysfs I/O
- `[record.c:fork]` — spawns external child processes
- `[record.c:signal]` — installs process signal handlers
- `[timeclient.c:connect]` — performs network / IPC socket I/O
- `[timeclient.c:__pmProcessCreate]` — spawns external child processes

## Verification

- Run: `cd qa && ./check`

# libpcp_qed

## Overview

Intermediate blueprint grouping `src/libpcp_qed` subdirectories (src) within Performance Co-Pilot.

## Subdirectories & Boundaries

- `src`: [`./src/README.md`](./src/README.md) - Core implementation module (`src/libpcp_qed/src`) for `libpcp_qed`, providing PCP library routines (`qed.h, qed_actionlist.h, qed_app.h, qed_bar.h`).

## Interface

- From `./src/`: `[qed_actionlist.h:QedActionList]` — data structure / class definition
- From `./src/`: `[qed_app.h:QedApp]` — data structure / class definition
- From `./src/`: `[qed_app.h:DebugOptions]` — typedef structure/enum

## Invariants

- From `./src/`: `[qed_app.cpp:pmGetOptions]` — CLI option validation invariant

## Side Effects

- From `./src/`: `[qed_timecontrol.h:socket]` — performs network / IPC socket I/O
- From `./src/`: `[qed_colorpicker.cpp:connect]` — performs network / IPC socket I/O

## Verification

- Run: `cd qa && ./check`

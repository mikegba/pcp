# libpcp_import1

## Overview

Intermediate blueprint grouping `src/libpcp_import1` subdirectories (src) within Performance Co-Pilot.

## Subdirectories & Boundaries

- `src`: [`./src/README.md`](./src/README.md) - Core implementation module (`src/libpcp_import1/src`) for `libpcp_import1`, providing PCP library routines (`import.h, private.h, archive.c, import.c`).

## Interface

- From `./src/`: `[import.h:PMI_CALL]` — macro / constant definition
- From `./src/`: `[import.h:PMI_MAXERRMSGLEN]` — macro / constant definition
- From `./src/`: `[import.h:PMI_ERR_BASE]` — macro / constant definition

## Invariants

- From `./src/`: `[archive.c:PM_ERR_NOCONTEXT]` — PCP error boundary check
- From `./src/`: `[import.c:PM_ERR_NOCONTEXT]` — PCP error boundary check

## Side Effects

- From `./src/`: `[archive.c:write]` — performs local filesystem or procfs/sysfs I/O
- From `./src/`: `[import.c:write]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

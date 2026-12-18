# libpcp_import

## Overview

Intermediate blueprint grouping `src/libpcp_import` subdirectories (src) within Performance Co-Pilot.

## Subdirectories & Boundaries

- `src`: [`./src/README.md`](./src/README.md) - Core implementation module (`src/libpcp_import/src`) for `libpcp_import`, providing PCP library routines (`private.h, archive.c, import.c, stuff.c`).

## Interface

- From `./src/`: `[private.h:pmi_metric]` — typedef structure/enum
- From `./src/`: `[private.h:pmi_indom]` — typedef structure/enum
- From `./src/`: `[private.h:pmi_handle]` — typedef structure/enum

## Invariants

- From `./src/`: `[archive.c:PM_ERR_LOGCHANGETYPE]` — PCP error boundary check
- From `./src/`: `[import.c:PM_ERR_LOGCHANGE]` — PCP error boundary check

## Side Effects

- From `./src/`: `[private.h:open]` — performs local filesystem or procfs/sysfs I/O
- From `./src/`: `[archive.c:open]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

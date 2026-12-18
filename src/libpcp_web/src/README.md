# src

## Overview

Core implementation module (`src/libpcp_web/src`) for `libpcp_web`, providing PCP library routines (`batons.h, discover.h, encoding.h, http_client.h`).

## Interface

- `[batons.h:series_baton_magic]` — typedef structure/enum
- `[batons.h:seriesBatonMagic]` — typedef structure/enum
- `[batons.h:seriesBatonPhase]` — typedef structure/enum
- `[batons.h:initSeriesBatonMagic]` — public declaration
- `[batons.h:seriesBatonCheckMagic]` — public declaration
- `[batons.h:seriesBatonCheckCount]` — public declaration
- `[batons.h:seriesBatonSetTraced]` — public declaration
- `[batons.h:seriesBatonReferences]` — public declaration
- `[batons.h:seriesBatonReference]` — public declaration
- `[batons.h:seriesBatonDereference]` — public declaration
- `[batons.h:void]` — public declaration
- `[batons.h:seriesBatonPhases]` — public declaration
- `[batons.h:seriesPassBaton]` — public declaration
- `[discover.h:pmDiscoverFlags]` — typedef structure/enum
- `[discover.h:pmDiscover]` — typedef structure/enum
- `[discover.h:discoverModuleData]` — typedef structure/enum
- `[discover.h:void]` — public declaration
- `[discover.h:pmSeriesDiscoverSource]` — public declaration
- `[discover.h:pmSeriesDiscoverClosed]` — public declaration
- `[discover.h:pmSeriesDiscoverLabels]` — public declaration

## Invariants

- `[batons.c:assert]` — runtime assertion invariant
- `[discover.c:PM_UNLOCK]` — thread-safety synchronization invariant
- `[discover.c:assert]` — runtime assertion invariant
- `[discover.c:PM_ERR_LOGREC]` — PCP error boundary check
- `[encoding.c:assert]` — runtime assertion invariant
- `[http_client.c:assert]` — runtime assertion invariant
- `[json_helpers.c:PM_ERR_NYI]` — PCP error boundary check
- `[load.c:assert]` — runtime assertion invariant
- `[load.c:PM_ERR_IPC]` — PCP error boundary check
- `[loggroup.c:assert]` — runtime assertion invariant

## Side Effects

- `[slots.h:connect]` — performs network / IPC socket I/O
- `[discover.c:pmNewContext]` — queries or mutates PCP metric context over PMAPI
- `[discover.c:__pmDecodeResult_ctx]` — performs network / IPC socket I/O
- `[discover.c:readdir]` — performs local filesystem or procfs/sysfs I/O
- `[discover.c:mmv_inc]` — maps or mutates shared memory segments
- `[http_client.c:socket]` — performs network / IPC socket I/O
- `[http_client.c:open]` — performs local filesystem or procfs/sysfs I/O
- `[load.c:pmLookupName]` — queries or mutates PCP metric context over PMAPI
- `[load.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[loggroup.c:write]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

# include

## Overview

Intermediate blueprint grouping `src/include` subdirectories (pcp) within Performance Co-Pilot.

## Subdirectories & Boundaries

- `pcp`: [`./pcp/README.md`](./pcp/README.md) - Public C/C++ header definitions and platform abstractions (`pmapi.h`, `pmda.h`, `libpcp.h`, `pmwebapi.h`, `pmjson.h`, `mmv_stats.h`, `trace.h`, `import.h`, `archive.h`) defining the PMAPI client interface, PMDA extension ABI, internal wire protocol PDUs, and time-series web APIs.

## Interface

- From `./pcp/`: `[pmapi.h:PMAPI_VERSION_4]` — Current default PMAPI version (4) introducing 64-bit timespec precision for Y2038 safety
- From `./pcp/`: `[pmapi.h:pmID]` — 32-bit unsigned integer metric identifier (`PM_ID_NULL = 0xffffffff`)
- From `./pcp/`: `[pmapi.h:pmInDom]` — 32-bit unsigned integer instance domain identifier (`PM_INDOM_NULL = 0xffffffff`, `PM_IN_NULL = 0xffffffff`)

## Invariants

- From `./pcp/`: `[pmapi.h:pmUnits]` — At most one `extraUnit` type (`PM_UNIT_TEMPERATURE`, `PM_UNIT_VOLTAGE`, `PM_UNIT_CURRENT`, `PM_UNIT_POWER`) may be set per metric, with `extraScale` in `[1..7]`
- From `./pcp/`: `[pmda.h:pmdaResult]` — Although `PMAPI_VERSION_4` uses high-resolution timestamps in `pmResult`, the PMCD/dbpmda/localcontext <-> PMDA boundary remains pinned to `pmResult_v2` (aliased as `pmdaResult`)

## Side Effects

- From `./pcp/`: `[pmda.h:PMDA_FETCH_DYNAMIC]` — Returning `PMDA_FETCH_DYNAMIC` (2) from `pmdaFetchCallBack` causes `libpcp_pmda` to free `avp->vp` after `__pmStuffValue`
- From `./pcp/`: `[libpcp.h:pmFetch]` — Queries or mutates PCP metric context over PMAPI

## Verification

- Run: `cd qa && ./check`

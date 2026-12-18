# pcp

## Overview

Public C/C++ header definitions and platform abstractions (`pmapi.h`, `pmda.h`, `libpcp.h`, `pmwebapi.h`, `pmjson.h`, `mmv_stats.h`, `trace.h`, `import.h`, `archive.h`) defining the PMAPI client interface, PMDA extension ABI, internal wire protocol PDUs, and time-series web APIs.

## Interface

- `[pmapi.h:PMAPI_VERSION_4]` — Current default PMAPI version (4) introducing 64-bit timespec precision for Y2038 safety
- `[pmapi.h:pmID]` — 32-bit unsigned integer metric identifier (`PM_ID_NULL = 0xffffffff`)
- `[pmapi.h:pmInDom]` — 32-bit unsigned integer instance domain identifier (`PM_INDOM_NULL = 0xffffffff`, `PM_IN_NULL = 0xffffffff`)
- `[pmapi.h:pmUnits]` — 32-bit bitfield encoding space, time, count, and extra unit dimensions and scales (`PM_SPACE_*`, `PM_TIME_*`, `PM_COUNT_ONE`, `PM_UNIT_*`)
- `[pmapi.h:pmDesc]` — Performance metric descriptor containing `pmid`, `type` (`PM_TYPE_*`), `indom`, `sem` (`PM_SEM_COUNTER`, `PM_SEM_INSTANT`, `PM_SEM_DISCRETE`), and `units`
- `[pmapi.h:PM_ERR_BASE2]` — Base offset (12345) for negative PMAPI error codes (`PM_ERR_GENERIC`, `PM_ERR_PMNS`, `PM_ERR_TIMEOUT`, `PM_ERR_IPC`, `PM_ERR_NOCONTEXT`, etc.)
- `[pmda.h:PMDA_INTERFACE_LATEST]` — Latest PMDA DSO/daemon interface version (`PMDA_INTERFACE_7` supporting metric label metadata)
- `[pmda.h:pmdaIoType]` — Enum of PMCD connection types (`pmdaPipe`, `pmdaInet`, `pmdaUnix`, `pmdaUnknown`, `pmdaIPv6`)
- `[pmda.h:pmdaIndom]` — Instance domain table entry pairing `pmInDom it_indom`, `int it_numinst`, and `pmdaInstid *it_set`
- `[pmda.h:pmdaMetric]` — Metric table entry pairing user handle `void *m_user` and `pmDesc m_desc`
- `[pmda.h:pmdaExt]` — PMDA extension state structure holding connection FDs/ports, metric/indom tables, `PMDA_EXT_FLAG_*` flags, and callbacks (`e_fetchCallBack`, `e_resultCallBack`, `e_checkCallBack`, `e_doneCallBack`, `e_endCallBack`, `e_labelCallBack`)
- `[pmda.h:pmdaInterface]` — Versioned union structure for PMDA DSO/daemon initialization and dispatch callbacks (`profile`, `fetch`, `desc`, `instance`, `text`, `store`, etc.)
- `[libpcp.h:SERVER_PORT]` — Default PMCD TCP port (44321), `PROXY_PORT` (44322), and `WEBAPI_PORT` (44323)
- `[libpcp.h:__pmSetInternalState]` — Sets internal `libpcp` execution state (`PM_STATE_APPL = 0` or `PM_STATE_PMCS = 1`)
- `[libpcp.h:__pmLock]` — Mutex locking primitives (`__pmInitLocks`, `__pmLock`, `__pmUnlock`, `__pmMultiThreaded`, `__pmLock_libpcp`)
- `[libpcp.h:__pmID_int]` — Internal 32-bit bitfield decoding `pmID` into `flag` (1b), `domain` (9b), `cluster` (12b), and `item` (10b)
- `[libpcp.h:__pmInDom_int]` — Internal 32-bit bitfield decoding `pmInDom` into `flag` (1b), `domain` (9b), and `serial` (22b)
- `[libpcp.h:__pmnsTree]` — Internal PMNS tree and hash table structure manipulated via `__pmExportPMNS`, `__pmNewPMNS`, `__pmUsePMNS`, `__pmFixPMNSHashTab`, `__pmAddPMNSNode`, `__pmHasPMNSFileChanged`
- `[libpcp.h:PDU_START]` — Binary protocol data unit type constants (`0x7000 PDU_ERROR` through `0x7017 PDU_DESCS/PDU_FINISH`) and `__pmPDU` 32-bit word type
- `[pmjson.h:json_metric_desc]` — JSON pointer metric extraction descriptor and flags (`json_flags`) used with `pmjsonGet`, `pmjsonInit`, `pmjsonInitIndom`, and `pmjsonPrint`
- `[pmwebapi.h:pmSeriesSettings]` — Asynchronous time-series query and load API (`pmSeriesSetup`, `pmSeriesDescs`, `pmSeriesLabels`, `pmSeriesInstances`, `pmSeriesMetrics`, `pmSeriesSources`, `pmSeriesValues`, `pmSeriesWindow`, `pmSeriesQuery`, `pmSeriesLoad`, `pmSeriesGC`)
- `[pmwebapi.h:pmWebTimerRegister]` — Thread-safe global timer registration and event-loop binding API (`pmWebTimerSetup`, `pmWebTimerRegister`, `pmWebTimerRelease`, `pmWebTimerClose`)
- `[pmwebapi.h:pmDiscoverSetup]` — Asynchronous archive and metric source discovery API (`pmDiscoverSetup`, `pmDiscoverSetSlots`, `pmDiscoverSetEventLoop`, `pmDiscoverSetConfiguration`, `pmDiscoverSetMetricRegistry`, `pmDiscoverClose`)
- `[pmwebapi.h:pmIniFileSetup]` — INI configuration dictionary API (`pmIniFileSetup`, `pmIniFileUpdate`, `pmIniFileLookup`, `pmIniFileFree`)
- `mingw`: [`./mingw/README.md`](./mingw/README.md) - Public C/C++ header definitions and platform abstractions under `src/include/pcp/mingw` (`grp.h, htop_mingw.h, langinfo.h, pwd.h`).

## Invariants

- `[pmapi.h:pmUnits]` — At most one `extraUnit` type (`PM_UNIT_TEMPERATURE`, `PM_UNIT_VOLTAGE`, `PM_UNIT_CURRENT`, `PM_UNIT_POWER`) may be set per metric, with `extraScale` in `[1..7]`
- `[pmda.h:pmdaResult]` — Although `PMAPI_VERSION_4` uses high-resolution timestamps in `pmResult`, the PMCD/dbpmda/localcontext <-> PMDA boundary remains pinned to `pmResult_v2` (aliased as `pmdaResult`)
- `[pmda.h:pmdaInterface]` — Each revision in the `pmdaInterface` union must remain backward-compatible with all earlier versions by preserving earlier fields unchanged; `domain` is set by `pmcd` or `pmdaDaemon`/`pmdaGetOpt` and must not be modified by the PMDA
- `[libpcp.h:PM_STATE_PMCS]` — When internal state is `PM_STATE_PMCS` (inside PMCD, a PMDA, or low-level PDU code), high-level PMAPI calls must not be invoked
- `[libpcp.h:__pmPDUInfo]` — `__pmPDUInfo.zero` bitfield must be 0 for 1.x compatibility and `licensed` must be 1 for 2.x compatibility
- `[libpcp.h:PM_LOCK]` — Thread-safety synchronization invariant across internal `libpcp` structures

## Side Effects

- `[pmda.h:PMDA_FETCH_DYNAMIC]` — Returning `PMDA_FETCH_DYNAMIC` (2) from `pmdaFetchCallBack` causes `libpcp_pmda` to free `avp->vp` after `__pmStuffValue`
- `[libpcp.h:pmFetch]` — Queries or mutates PCP metric context over PMAPI
- `[libpcp.h:connect]` — Performs network / IPC socket I/O with PMCD or pmproxy
- `[mmv_stats.h:mmv_inc]` — Maps or mutates shared memory segments for Memory Mapped Values

## Verification

- Run: `cd qa && ./check`

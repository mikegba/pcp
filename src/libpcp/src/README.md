# src

## Overview

Core `libpcp` runtime implementation (`context.c`, `fetch.c`, `pdu.c`, `pmns.c`, `logutil.c`, `interp.c`, `derive_fetch.c`, `secureconnect.c`) providing PMAPI context management, wire protocol PDU serialization, PMNS resolution, derived metrics evaluation, and multi-volume archive log I/O.

## Interface

- `[context.c:__pmHandleToPtr]` — Maps a public context handle to a locked `__pmContext` pointer
- `[context.c:__pmPtrToHandle]` — Returns the integer `c_handle` for a `__pmContext` pointer
- `[context.c:pmGetHostName]` — Retrieves the hostname associated with a given context handle
- `[fetch.c:__pmPrepareFetch]` — Rewrites requested PMID list for derived metrics via `__dmprefetch` prior to fetching
- `[fetch.c:__pmFinishResult]` — Post-processes fetch results for derived metrics via `__dmpostfetch`
- `[fetch.c:__pmDumpFetchFlags]` — Formats and prints PMCD state change bitflags (`PMCD_AGENT_CHANGE`, `PMCD_LABEL_CHANGE`, `PMCD_NAMES_CHANGE`, `PMCD_HOSTNAME_CHANGE`)
- `[fetch.c:__pmFetch]` — Internal fetch dispatcher supporting `PM_CONTEXT_HOST` (`PDU_HIGHRES_FETCH` / `PDU_FETCH`), `PM_CONTEXT_LOCAL` (`__pmFetchLocal`), and `PM_CONTEXT_ARCHIVE` (`__pmLogFetch`)
- `[pdu.c:__pmDumpPDUTrace]` — Dumps the ring buffer of the last `NUMTRACE` (8) transmitted/received PDUs
- `[pdu.c:__pmSetRequestTimeout]` — Sets the global PDU request timeout (`req_wait`)
- `[pdu.c:__pmRequestTimeout]` — Returns the PDU request timeout in seconds, initializing from `$PMCD_REQUEST_TIMEOUT` on first call
- `[pmns.c:init_pmns_lock]` — Initializes `pmns_lock`, `pmns_fix_lock`, and `pmns_pmapi_lock` mutexes
- `[pmns.c:__pmPrintMetricNames]` — Prints an array of metric names separated by `sep` to a `FILE` stream
- `[pmns.c:__pmUsePMNS]` — Overrides the thread-local `curr_pmns` pointer with an externally supplied `__pmnsTree`
- `[logutil.c:__pmLogVersion]` — Extracts the archive format version from `__pmLogCtl->label.magic` (`& 0xff`)
- `[logutil.c:__pmLogChangeVol]` — Closes the current archive volume stream, opens volume `vol`, validates its label via `__pmLogChkLabel`, and updates `acp->ac_curvol`
- `[logutil.c:__pmLogName_r]` — Formats archive volume filenames (`.index` for `PM_LOG_VOL_TI`, `.meta` for `PM_LOG_VOL_META`, or `.<vol>`)
- `[logutil.c:__pmLogNewFile]` — Creates a new archive volume file stream
- `[interp.c:cache_read]` — Reads archive records in `PM_MODE_FORW` or `PM_MODE_BACK` using a 4-entry (`NUMCACHE`) LFU read cache per archive control struct

## Invariants

- `[context.c:__pmHandleToPtr]` — Lock ordering invariant: `__pmHandleToPtr` returns with `ctxp->c_lock` locked; while holding any context's `c_lock`, callers must never acquire `contexts_lock` and must release `c_lock` when finished
- `[context.c:curr_handle]` — `curr_handle` and `curr_ctxp` are thread-private (`__thread`) when `PM_MULTI_THREAD` is enabled, while `contexts[]`, `contexts_map[]`, `contexts_len`, `last_handle`, and `backoff[]` are guarded by `contexts_lock`
- `[fetch.c:__pmFetch]` — `PM_CONTEXT_LOCAL` requires single-threaded execution in `PM_SCOPE_DSO_PMDA` (returns `PM_ERR_THREAD` if multi-threaded); if `ctxp` is passed non-NULL to `__pmFetch`, `ctxp->c_lock` must already be locked
- `[pdu.c:pduread]` — `fd` must be `>= 0` (asserted); callers of `__pmGetPDU` receive a pinned PDU buffer from `__pmFindPDUBuf` and must unpin it via `__pmUnpinPDUBuf`
- `[pmns.c:lock_ctx_and_pmns]` — Always acquires the context lock (`ctxp->c_lock`) before acquiring `pmns_lock` to preserve lock hierarchy
- `[logutil.c:pmid_ctl]` — `pmid_ctl.pc_numval` must be 0 so it can alias a `pmValueSet` with no values; `checkLabelConsistency` requires all archives in a multi-archive context to match `ac_log_list[0]->hostname` (else `PM_ERR_LOGHOST`)
- `[interp.c:cache_read]` — Must be called with the context lock held; cache entries are invalidated whenever crossing volume/archive boundaries or when a virtual mark record (`ac_mark_done`) is generated

## Side Effects

- `[context.c:waitawhile]` — Reads `$PMCD_RECONNECT_TIMEOUT` from environment on first failure, allocates/updates `backoff[]` under `contexts_lock`, and updates `ctl->pc_timeout` and `ctl->pc_again`
- `[fetch.c:__pmUpdateProfile]` — Transmits the current instance profile via `__pmSendProfile` over `fd` if `ctxp->c_sent == 0` and sets `ctxp->c_sent = 1`
- `[fetch.c:__pmFetch]` — Sends `PDU_HIGHRES_FETCH` or `PDU_FETCH` over the PMCD socket, receives response PDUs, and updates `ctxp->c_origin` to `(*result)->timestamp` for non-interpolated archive fetches
- `[pdu.c:__pmPDUCntIn]` — Updates global diagnostic counters `__pmPDUCntIn[]` / `__pmPDUCntOut[]` and circular `tracebuf[NUMTRACE]`; `__pmRequestTimeout` reads `$PMCD_REQUEST_TIMEOUT` from environment; `pduread` calls `SetCommTimeouts` on Win32 pipes
- `[logutil.c:__pmLogChangeVol]` — Resets IPC state (`__pmResetIPC`), closes existing `acp->ac_mfp`, opens the new archive volume file under `logutil_lock`, and updates global counter `__pmLogReads` on log reads
- `[interp.c:cache_read]` — Allocates `acp->ac_cache` (`NUMCACHE = 4` entries), seeks `acp->ac_mfp` (`__pmFseek`) on cache hits, reads archive records via `__pmLogRead_ctx` on misses, and updates `nr_cache[]` / `nr[]` diagnostic counters

## Verification

- Run: `cd qa && ./check`

# libpcp

## Overview

Intermediate blueprint grouping `src/libpcp` subdirectories (src) within Performance Co-Pilot.

## Subdirectories & Boundaries

- `src`: [`./src/README.md`](./src/README.md) - Core `libpcp` runtime implementation (`context.c`, `fetch.c`, `pdu.c`, `pmns.c`, `logutil.c`, `interp.c`, `derive_fetch.c`, `secureconnect.c`) providing PMAPI context management, wire protocol PDU serialization, PMNS resolution, derived metrics evaluation, and multi-volume archive log I/O.

## Interface

- From `./src/`: `[context.c:__pmHandleToPtr]` — Maps a public context handle to a locked `__pmContext` pointer
- From `./src/`: `[context.c:__pmPtrToHandle]` — Returns the integer `c_handle` for a `__pmContext` pointer
- From `./src/`: `[context.c:pmGetHostName]` — Retrieves the hostname associated with a given context handle

## Invariants

- From `./src/`: `[context.c:__pmHandleToPtr]` — Lock ordering invariant: `__pmHandleToPtr` returns with `ctxp->c_lock` locked; while holding any context's `c_lock`, callers must never acquire `contexts_lock` and must release `c_lock` when finished
- From `./src/`: `[context.c:curr_handle]` — `curr_handle` and `curr_ctxp` are thread-private (`__thread`) when `PM_MULTI_THREAD` is enabled, while `contexts[]`, `contexts_map[]`, `contexts_len`, `last_handle`, and `backoff[]` are guarded by `contexts_lock`

## Side Effects

- From `./src/`: `[context.c:waitawhile]` — Reads `$PMCD_RECONNECT_TIMEOUT` from environment on first failure, allocates/updates `backoff[]` under `contexts_lock`, and updates `ctl->pc_timeout` and `ctl->pc_again`
- From `./src/`: `[fetch.c:__pmUpdateProfile]` — Transmits the current instance profile via `__pmSendProfile` over `fd` if `ctxp->c_sent == 0` and sets `ctxp->c_sent = 1`

## Verification

- Run: `cd qa && ./check`

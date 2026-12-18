# simple

## Overview

Performance Metrics Domain Agent (PMDA) for `simple`, collecting and exporting `simple` subsystem metrics to `pmcd` (`simple.c`).

## Interface

- `[simple.c:simple_init]` — Public PMDA initialization entry point (for both DSO and daemon modes) using `PMDA_INTERFACE_7`, registering `simple_fetch`, `simple_store`, `simple_instance`, `simple_label`, `simple_fetchCallBack`, and `simple_labelCallBack`.
- `[simple.c:main]` — Daemon entry point parsing options (`-D`, `-d`, `-i`, `-l`, `-p`, `-u`, `-U`, `-6`, `-?`) and running `pmdaMain`.
- `[simple.c:metrictab]` — Defines 5 metrics: `simple.numfetch` (`PMDA_PMID(0,0)`), `simple.colors` (`PMDA_PMID(0,1)`, `COLOR_INDOM`), `simple.time.user` (`PMDA_PMID(1,2)`), `simple.time.sys` (`PMDA_PMID(1,3)`), and `simple.now` (`PMDA_PMID(2,4)`, `NOW_INDOM`).
- `[simple.c:indomtab]` — Declares static `COLOR_INDOM` (`0`: `"red"`, `"green"`, `"blue"`) and dynamic `NOW_INDOM` (`1`: `"sec"`, `"min"`, `"hour"` via `pmdaCache`).

## Invariants

- `[simple.c:longopts]` — Exactly one IPC transport option (`PMDAOPT_INET`, `PMDAOPT_PIPE`, `PMDAOPT_UNIX`, or `PMDAOPT_IPV6`) may appear when running as a daemon.
- `[simple.c:simple_fetchCallBack]` — Non-null instance IDs (`inst != PM_IN_NULL`) are only valid for `(cluster 0, item 1)` and `(cluster 2, item 4)`; all other metrics require `PM_IN_NULL` or return `PM_ERR_INST`.
- `[simple.c:simple_store]` — Only cluster `0` metrics (`simple.numfetch` and `simple.color`) are storable; `simple.numfetch` clamps negative values to `0` with `PM_ERR_BADSTORE`, `simple.color` bounds values to `[0, 255]` (`PM_ERR_BADSTORE` outside range), and cluster `1` or `2` metrics reject stores with `PM_ERR_PERMISSION`.

## Side Effects

- `[simple.c:simple_fetch]` / `[simple.c:simple_fetchCallBack]` — Increments global `numfetch` on every `pmFetch`, advances `red`, `green`, `blue` counters modulo `256` on fetch, and calls `__pmProcessRunTimes` once per fetch when cluster `1` is queried.
- `[simple.c:simple_timenow_check]` / `[simple.c:simple_timenow_init]` / `[simple.c:simple_timenow_clear]` — Stats and reads `$PCP_PMDAS_DIR/simple/simple.conf` on fetch/instance calls; when `st_mtime` changes, marks `NOW_INDOM` cache entries inactive (`PMDA_CACHE_INACTIVE`) and re-populates active slices (`PMDA_CACHE_ADD`) into `pmdaCache`.
- `[simple.c:simple_store]` — Mutates global `numfetch`, `red`, `green`, and `blue` state in response to `pmStore` requests.
- `[simple.c:simple_init]` / `[simple.c:main]` — Sets process identity (`pmSetProcessIdentity`), opens log file `simple.log` (`pmdaOpenLog`), and logs errors/warnings via `pmNotifyErr`.

## Verification

- Run: `cd qa && ./check`

# atop

## Overview

Full-screen interactive system and process monitor (`pcp-atop`) and system activity reporter (`pcp-atopsar`) backed by PMAPI and `libpcp_import` (`atop.c`, `atopsar.c`, `various.c`).

## Interface

- `[GNUmakefile:CMDTARGET]` — Builds `pcp-atop$(EXECSUFFIX)` installed at `$(PCP_BINADM_DIR)/pcp-atop$(EXECSUFFIX)` with symlinks `pcp-atopsar`, `$(PCP_BIN_DIR)/atop`, and `$(PCP_BIN_DIR)/atopsar`
- `[atop.h:ATOP_VERSION]` — Macro defining upstream base version `"2.12.1"`
- `[atop.h:struct visualize]` — Pluggable visualization vtable (`show_samp`, `show_error`, `show_end`, `show_usage`, `prep`, `next`)
- `[atop.h:supportflags]` — Feature bitmask (`ACCTACTIVE`, `IOSTAT`, `NETATOP`, `NETATOPD`, `CONTAINERSTAT`, `GPUSTAT`, `CGROUPV2`, `IBSTAT`, `IPCSTAT`, `LLCSTAT`, `NETBPF`, `NFSSTAT`, `PSISTAT`, `LVMSTAT`, `MDDSTAT`)
- `[atop.c:main]` — Entry point for `pcp-atop` and `pcp-atopsar`; parses `/etc/atoprc`, `$HOME/.atoprc`, PCP long options (`--hotproc`, `PMOPT_*`), and short flags
- `[atop.c:engine]` — Main sampling loop driving `photosyst`, `photoproc`, `acctphotoproc`, `gpuphotoproc`, `deviatsyst`, `gpumergeproc`, `deviattask`, `rawwrite_flush`, and `vis.show_samp`
- `[atopsar.c:atopsar]` — Entry point and reporting loop (`reportlive`, `reportraw`) for system-level sar reports (`sarflags`: `"b:e:SxCMh:Hr:R:aA"`)
- `[various.c:setup_options]` — Initializes `pmOptions` with `--hotproc` and standard PCP long options (`PMOPT_ALIGN`, `PMOPT_ARCHIVE`, `PMOPT_DEBUG`, `PMOPT_HOST`, `PMOPT_START`, `PMOPT_SAMPLES`, `PMOPT_FINISH`, `PMOPT_INTERVAL`, `PMOPT_TIMEZONE`, `PMOPT_HOSTZONE`, `PMOPT_VERSION`)
- `[various.c:setup_globals]` — Establishes PMAPI context, fetches `hostmetrics`, and initializes `photosyst`/`photoproc`/`gpuphotoproc` and hardware inventory globals
- `[various.c:setup_metrics]` — Resolves metric names via `pmLookupName` and descriptors via `pmLookupDesc`, registering metrics for PMI writing when `rawwriteflag` is set
- `[various.c:fetch_metrics]` — Sets PMAPI mode via `pmSetMode` and fetches metrics via `pmFetch`, staging results via `rawwrite_put` when recording
- `[various.c:rawwrite_open]` — Opens `libpcp_import` (PMI) archive context for `-w` recording, writes `Latest` folio, and configures volume rotation via `LOGVOLSIZE`
- `[photosyst.h:struct sstat]` — System-level statistics aggregate structure (`cpu`, `mem`, `net`, `intf`, `memnuma`, `cpunuma`, `dsk`, `nfs`, `cfs`, `psi`, `gpu`, `ifb`, `llc`, `www`)
- `[photoproc.h:struct tstat]` — Per-task/process statistics structure (`gen`, `cpu`, `dsk`, `mem`, `net`, `gpu`) and process database API (`pdb_*`)

## Invariants

- `[GNUmakefile:BUILD_ATOP]` — Built only when `TARGET_OS` is in `(linux, mingw)` and `HAVE_NCURSESW` is `"true"`
- `[atop.c:main]` — `rawwrite_open(rawname)` must be called before `setup_globals(&opts)` so `pmi_ctx` is valid when `setup_metrics` calls `rawwrite_register`, and `rawwrite_init()` must be called after `setup_globals(&opts)`
- `[atop.c:engine]` — Exited process count per interval is capped at `MAXACCTPROCS` (`(50*1024*1024)/sizeof(struct tstat)`) to prevent unbounded memory growth
- `[atop.c:readrc]` — Configuration tag `"pacctdir"` has `sysonly=1` and is rejected in user `$HOME/.atoprc` files
- `[various.c:extract_string_index]` — When `buflen == 1`, `buffer[0]` is assigned a single character and is NOT null-terminated
- `[various.c:lookslikedatetome]` — 8-digit date strings must start with `'2'` (year 2xxx), month first digit `<= '1'`, day first digit `<= '3'`

## Side Effects

- `[atop.c:main]` — Reads `/etc/atoprc` and `$HOME/.atoprc`; installs `SIGHUP` and `SIGTERM` handlers (`cleanstop_signal`); enables process accounting via `acctswon()`
- `[atop.c:engine]` — Installs `SIGUSR1` (`getusr1`), `SIGUSR2` (`getusr2`), and `SIGALRM` (`getalarm`) signal handlers and sets `ITIMER_REAL` interval timer via `setalarm()`
- `[various.c:setup_origin]` — In live mode, executes `pmStore` on PMID `(3,10,2)` (`proc.control.perclient.threads = 1`) to enable thread reporting
- `[various.c:setup_context]` — On local `pmcd` connection failure, mutates environment variables `PCP_PMCDCONF_FILE` and `PMNS_DEFAULT` and falls back to `PM_CONTEXT_LOCAL`
- `[various.c:fetch_metrics]` — On IPC/connection errors (`PM_ERR_IPC`, `-ECONNRESET`, `PM_ERR_TIMEOUT`, `-EPIPE`), attempts `pmReconnectContext` or falls back to `PM_CONTEXT_LOCAL` on localhost
- `[various.c:rawwrite_open]` — Creates archive directory (`__pmMakePath`), double-forks background `"$PCP_BINADM_DIR/atop-daily --compress-only <dir>"`, opens PMI archive (`<dir>/<host>-YYYYMMDD`), atomically writes `<dir>/Latest` folio via `Latest.tmp` rename, and registers `rawarchive_compress_volume` callback

## Verification

- Run: `cd qa && ./check`

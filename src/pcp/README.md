# pcp

## Overview

Top-level `pcp(1)` command-line dispatcher (`pcp.sh`) and subcommand suite (`pcp-*`) for system performance summary and monitoring tools.

## Interface

- `[GNUmakefile:SUBDIRS]` — Subdirectory build list: `atop`, `buddyinfo`, `dmcache`, `dstat`, `free`, `geolocate`, `htop`, `iostat`, `ipcs`, `meminfo`, `mpstat`, `netstat`, `numastat`, `nfsiostat`, `pidstat`, `ps`, `python`, `rocestat`, `shping`, `slabinfo`, `ss`, `summary`, `tapestat`, `uptime`, `verify`, `vmstat`, `xsos`, `zoneinfo`
- `[GNUmakefile:default_pcp]` — Default build target recursing into `$(SUBDIRS)`
- `[GNUmakefile:install_pcp]` — Installs `pcp.sh` to `$(PCP_BIN_DIR)/pcp$(SHELLSUFFIX)` (mode 755) and recurses into `$(SUBDIRS)`
- `[pcp.sh:getopts]` — CLI flags parsed via `pmgetopt`: `-A/--align`, `-a/--archive`, `-D/--debug`, `-g/--guimode`, `-h/--host`, `-L/--local-PMDA`, `-n/--namespace`, `-O/--origin`, `-P/--pmie`, `-p/--guiport`, `-S/--start`, `-s/--samples`, `-T/--finish`, `-t/--interval`, `-V/--version`, `-Z/--timezone`, `-z/--hostzone`, `-?/--help`
- `[pcp.sh:_usage]` — Discovers executable `pcp-*` subcommands in `$PCP_BINADM_DIR` and `$HOME/.pcp/bin` and prints usage
- `[pcp.sh:_fmt]` — Formats command list to width 64 using platform-appropriate `fmt` flags
- `[pcp.sh:_cheap_and_nasty_path]` — Fallback path canonicalization when `realpath(1)` is unavailable
- `atop`: [`./atop/README.md`](./atop/README.md) - Full-screen interactive system and process monitor (`pcp-atop`) and system activity reporter (`pcp-atopsar`) backed by PMAPI and `libpcp_import` (`atop.c`, `atopsar.c`, `various.c`).
- `buddyinfo`: [`./buddyinfo/README.md`](./buddyinfo/README.md) - `pcp-buddyinfo` subcommand utility reporting `buddyinfo` performance metrics via PMAPI (`pcp-buddyinfo.py`).
- `dmcache`: [`./dmcache/README.md`](./dmcache/README.md) - `pcp-dmcache` subcommand utility reporting `dmcache` performance metrics via PMAPI (`pcp-dmcache.py`).
- `dstat`: [`./dstat/README.md`](./dstat/README.md) - `pcp-dstat` subcommand utility reporting `dstat` performance metrics via PMAPI (`pcp-dstat.py`).
- `free`: [`./free/README.md`](./free/README.md) - `pcp-free` subcommand utility reporting `free` performance metrics via PMAPI (`pcp-free.py`).
- `geolocate`: [`./geolocate/README.md`](./geolocate/README.md) - `pcp-geolocate` subcommand utility reporting `geolocate` performance metrics via PMAPI (`pcp-geolocate.py`).
- `iostat`: [`./iostat/README.md`](./iostat/README.md) - `pcp-iostat` subcommand utility reporting `iostat` performance metrics via PMAPI (`pcp-iostat.py`).
- `ipcs`: [`./ipcs/README.md`](./ipcs/README.md) - `pcp-ipcs` subcommand utility reporting `ipcs` performance metrics via PMAPI (`pcp-ipcs.py`).
- `meminfo`: [`./meminfo/README.md`](./meminfo/README.md) - `pcp-meminfo` subcommand utility reporting `meminfo` performance metrics via PMAPI (`pcp-meminfo.py`).
- `mpstat`: [`./mpstat/README.md`](./mpstat/README.md) - `pcp-mpstat` subcommand utility reporting `mpstat` performance metrics via PMAPI (`pcp-mpstat.py`).
- `netstat`: [`./netstat/README.md`](./netstat/README.md) - `pcp-netstat` subcommand utility reporting `netstat` performance metrics via PMAPI (`pcp-netstat.py`).
- `nfsiostat`: [`./nfsiostat/README.md`](./nfsiostat/README.md) - `pcp-nfsiostat` subcommand utility reporting `nfsiostat` performance metrics via PMAPI (`pcp-nfsiostat.py`).
- `numastat`: [`./numastat/README.md`](./numastat/README.md) - `pcp-numastat` subcommand utility reporting `numastat` performance metrics via PMAPI (`pcp-numastat.py`).
- `pidstat`: [`./pidstat/README.md`](./pidstat/README.md) - `pcp-pidstat` subcommand utility reporting `pidstat` performance metrics via PMAPI (`pcp-pidstat.py`).
- `ps`: [`./ps/README.md`](./ps/README.md) - `pcp-ps` subcommand utility reporting `ps` performance metrics via PMAPI (`pcp-ps.py`).
- `python`: [`./python/README.md`](./python/README.md) - `pcp-python` subcommand utility reporting `python` performance metrics via PMAPI (`pcp-python.sh`).
- `rocestat`: [`./rocestat/README.md`](./rocestat/README.md) - `pcp-rocestat` subcommand utility reporting `rocestat` performance metrics via PMAPI (`pcp-rocestat.py`).
- `shping`: [`./shping/README.md`](./shping/README.md) - `pcp-shping` subcommand utility reporting `shping` performance metrics via PMAPI (`pcp-shping.sh`).
- `slabinfo`: [`./slabinfo/README.md`](./slabinfo/README.md) - `pcp-slabinfo` subcommand utility reporting `slabinfo` performance metrics via PMAPI (`pcp-slabinfo.py`).
- `ss`: [`./ss/README.md`](./ss/README.md) - `pcp-ss` subcommand utility reporting `ss` performance metrics via PMAPI (`pcp-ss.py`).
- `summary`: [`./summary/README.md`](./summary/README.md) - `pcp-summary` subcommand utility reporting `summary` performance metrics via PMAPI (`pcp-summary.sh`).
- `tapestat`: [`./tapestat/README.md`](./tapestat/README.md) - `pcp-tapestat` subcommand utility reporting `tapestat` performance metrics via PMAPI (`pcp-tapestat.py`).
- `uptime`: [`./uptime/README.md`](./uptime/README.md) - `pcp-uptime` subcommand utility reporting `uptime` performance metrics via PMAPI (`pcp-uptime.py`).
- `verify`: [`./verify/README.md`](./verify/README.md) - `pcp-verify` subcommand utility reporting `verify` performance metrics via PMAPI (`pcp-verify.py`).
- `vmstat`: [`./vmstat/README.md`](./vmstat/README.md) - `pcp-vmstat` subcommand utility reporting `vmstat` performance metrics via PMAPI (`pcp-vmstat.sh`).
- `zoneinfo`: [`./zoneinfo/README.md`](./zoneinfo/README.md) - `pcp-zoneinfo` subcommand utility reporting `zoneinfo` performance metrics via PMAPI (`pcp-zoneinfo.py`).

## Invariants

- `[pcp.sh:PCP_DIR]` — Requires PCP environment configuration (`pcp.env`) to be sourced
- `[pcp.sh:command]` — Defaults subcommand to `summary` when invoked with no positional arguments (`$# -eq 0`)
- `[pcp.sh:command]` — Resolves subcommand in order: `$HOME/.pcp/bin/pcp-$command`, `$PCP_BINADM_DIR/pcp-$command`, or executable `$command` in `PATH`/cwd
- `[pcp.sh:_cheap_and_nasty_path]` — Requires exactly 1 non-empty argument or exits with status 1

## Side Effects

- `[pcp.sh:tmp]` — Creates temporary directory `$PCP_TMPFILE_DIR/pcp.XXXXXXXXX` via `mktemp -d` and removes it on exit trap (`0 1 2 3 15`) or prior to `exec`
- `[pcp.sh:PCP_*]` — Exports environment variables for child `pcp-*` tools (`PCP_ALIGN_TIME`, `PCP_ARCHIVE`, `PCP_DEBUG`, `PCP_GUIMODE`, `PCP_HOST`, `PCP_LOCALMODE`, `PCP_NAMESPACE`, `PCP_ORIGIN_TIME`, `PCP_GUIPORT`, `PCP_START_TIME`, `PCP_SAMPLES`, `PCP_FINISH_TIME`, `PCP_INTERVAL`, `PCP_TIMEZONE`, `PCP_HOSTZONE`)
- `[pcp.sh:exec]` — Replaces shell process via `exec $command $opts "$@"`

## Verification

- Run: `cd qa && ./check`

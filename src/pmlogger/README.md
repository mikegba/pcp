# pmlogger

## Overview

PCP archive management and maintenance utility (`pmlogger`) operating on `pmlogger` archive volumes (`pmlogger_check.sh, pmlogger_daily.sh, pmlogger_daily_report.sh, pmlogger_farm.sh`).

## Interface

- `[pmlogger_check.sh:_cleanup]` — shell function
- `[pmlogger_check.sh:_compress_now]` — shell function
- `[pmlogger_check.sh:_restarting]` — shell function
- `[pmlogger_check.sh:_get_configfile]` — shell function
- `[pmlogger_check.sh:_configure_pmlogger]` — shell function
- `[pmlogger_check.sh:_get_logfile]` — shell function
- `[pmlogger_check.sh:_wait_for_pmcd]` — shell function
- `[pmlogger_check.sh:_check_archive]` — shell function
- `[pmlogger_check.sh:_check_logger]` — shell function
- `[pmlogger_check.sh:_callback_log_control]` — shell function
- `[pmlogger_check.sh:pmgetopt]` — CLI argument parser
- `[pmlogger_daily.sh:_cleanup]` — shell function
- `[pmlogger_daily.sh:_timespec]` — shell function
- `[pmlogger_daily.sh:_fmt]` — shell function
- `[pmlogger_daily.sh:_add_callback]` — shell function
- `[pmlogger_daily.sh:_usage]` — shell function
- `[pmlogger_daily.sh:_calculate_total_size]` — shell function
- `[pmlogger_daily.sh:_calculate_archive_size]` — shell function
- `[pmlogger_daily.sh:_skipping]` — shell function
- `[pmlogger_daily.sh:_filter_filename]` — shell function
- `src`: [`./src/README.md`](./src/README.md) - Core implementation of the `pmlogger` performance metrics archive logging daemon (`pmlogger.c, fetch.c, callback.c, dopdu.c`).

## Invariants

- `[pmlogger_check.sh:PCP_DIR]` — requires PCP environment configuration (`pcp.env`) to be sourced
- `[pmlogger_daily.sh:PCP_DIR]` — requires PCP environment configuration (`pcp.env`) to be sourced
- `[pmlogger_daily_report.sh:PCP_DIR]` — requires PCP environment configuration (`pcp.env`) to be sourced
- `[pmlogger_farm.sh:PCP_DIR]` — requires PCP environment configuration (`pcp.env`) to be sourced
- `[pmlogger_janitor.sh:PCP_DIR]` — requires PCP environment configuration (`pcp.env`) to be sourced
- `[pmlogger_merge.sh:PCP_DIR]` — requires PCP environment configuration (`pcp.env`) to be sourced
- `[pmlogger_rewrite.sh:PCP_DIR]` — requires PCP environment configuration (`pcp.env`) to be sourced
- `[pmnewlog.sh:PCP_DIR]` — requires PCP environment configuration (`pcp.env`) to be sourced
- `[utilproc.sh:pmlock]` — acquires exclusive lockfile before modifying shared state

## Side Effects

- `[pmlogger_check.sh:pmsignal]` — sends signals to running PCP daemons/processes
- `[pmlogger_check.sh:pmlogger]` — invokes PCP daemon or utility binaries
- `[pmlogger_check.sh:rm]` — creates, rotates, or removes filesystem logs/archives/configs
- `[pmlogger_check.sh:pmpost]` — writes operational notices to system/PCP logs
- `[pmlogger_daily.sh:pmsignal]` — sends signals to running PCP daemons/processes
- `[pmlogger_daily.sh:pmlogger]` — invokes PCP daemon or utility binaries
- `[pmlogger_daily.sh:rm]` — creates, rotates, or removes filesystem logs/archives/configs
- `[pmlogger_daily.sh:pmpost]` — writes operational notices to system/PCP logs
- `[pmlogger_daily_report.sh:pmlogger]` — invokes PCP daemon or utility binaries
- `[pmlogger_daily_report.sh:mkdir]` — creates, rotates, or removes filesystem logs/archives/configs

## Verification

- Run: `cd qa && ./check`

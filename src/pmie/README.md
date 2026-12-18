# pmie

## Overview

Performance Co-Pilot daemon/client component (`pmie`) implemented in `pmie2col.sh, pmie_check.sh, pmie_daily.sh, pmie_farm.sh`.

## Interface

- `[pmie2col.sh:_usage]` — shell function
- `[pmie2col.sh:pmgetopt]` — CLI argument parser
- `[pmie_check.sh:_unsymlink_path]` — shell function
- `[pmie_check.sh:_cleanup]` — shell function
- `[pmie_check.sh:_error]` — shell function
- `[pmie_check.sh:_warning]` — shell function
- `[pmie_check.sh:_restarting]` — shell function
- `[pmie_check.sh:_lock]` — shell function
- `[pmie_check.sh:_unlock]` — shell function
- `[pmie_check.sh:_check_logfile]` — shell function
- `[pmie_check.sh:_check_pmie]` — shell function
- `[pmie_check.sh:_get_configfile]` — shell function
- `[pmie_check.sh:pmgetopt]` — CLI argument parser
- `[pmie_daily.sh:_unsymlink_path]` — shell function
- `[pmie_daily.sh:_cleanup]` — shell function
- `[pmie_daily.sh:_usage]` — shell function
- `[pmie_daily.sh:_error]` — shell function
- `[pmie_daily.sh:_warning]` — shell function
- `[pmie_daily.sh:_report]` — shell function
- `[pmie_daily.sh:_unlock]` — shell function
- `src`: [`./src/README.md`](./src/README.md) - Core implementation of the `pmie` Performance Metrics Inference Engine for rule-based automated monitoring and actions (`pmie.c, eval.c, syntax.c, pragmatics.c`).

## Invariants

- `[pmie2col.sh:PCP_DIR]` — requires PCP environment configuration (`pcp.env`) to be sourced
- `[pmie_check.sh:PCP_DIR]` — requires PCP environment configuration (`pcp.env`) to be sourced
- `[pmie_check.sh:pmlock]` — acquires exclusive lockfile before modifying shared state
- `[pmie_daily.sh:PCP_DIR]` — requires PCP environment configuration (`pcp.env`) to be sourced
- `[pmie_daily.sh:pmlock]` — acquires exclusive lockfile before modifying shared state
- `[pmie_farm.sh:PCP_DIR]` — requires PCP environment configuration (`pcp.env`) to be sourced

## Side Effects

- `[pmie2col.sh:pmie]` — invokes PCP daemon or utility binaries
- `[pmie2col.sh:rm]` — creates, rotates, or removes filesystem logs/archives/configs
- `[pmie_check.sh:pmsignal]` — sends signals to running PCP daemons/processes
- `[pmie_check.sh:pmie]` — invokes PCP daemon or utility binaries
- `[pmie_check.sh:rm]` — creates, rotates, or removes filesystem logs/archives/configs
- `[pmie_check.sh:pmpost]` — writes operational notices to system/PCP logs
- `[pmie_daily.sh:pmsignal]` — sends signals to running PCP daemons/processes
- `[pmie_daily.sh:pmie]` — invokes PCP daemon or utility binaries
- `[pmie_daily.sh:rm]` — creates, rotates, or removes filesystem logs/archives/configs
- `[pmie_farm.sh:pmie]` — invokes PCP daemon or utility binaries

## Verification

- Run: `cd qa && ./check`

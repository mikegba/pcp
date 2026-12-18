# ctl-tools

## Overview

PCP component `src/ctl-tools`: Control script for managing pmlogger and pmie instances. (`ctl-tools.sh, pmiectl.sh, pmlogctl.sh`).

## Interface

- `[ctl-tools.sh:_cleanup]` — shell function
- `[ctl-tools.sh:_warning]` — shell function
- `[ctl-tools.sh:_error]` — shell function
- `[ctl-tools.sh:_lock]` — shell function
- `[ctl-tools.sh:_unlock]` — shell function
- `[ctl-tools.sh:_egrep]` — shell function
- `[ctl-tools.sh:_usage]` — shell function
- `[ctl-tools.sh:_do_env_subst]` — shell function
- `[ctl-tools.sh:_do_env_file]` — shell function
- `[ctl-tools.sh:_get_matching_hosts]` — shell function
- `[ctl-tools.sh:pmgetopt]` — CLI argument parser

## Invariants

- `[ctl-tools.sh:pmlock]` — acquires exclusive lockfile before modifying shared state
- `[ctl-tools.sh:id -u]` — verifies user/root execution privileges
- `[pmiectl.sh:PCP_DIR]` — requires PCP environment configuration (`pcp.env`) to be sourced
- `[pmlogctl.sh:PCP_DIR]` — requires PCP environment configuration (`pcp.env`) to be sourced

## Side Effects

- `[ctl-tools.sh:pmsignal]` — sends signals to running PCP daemons/processes
- `[ctl-tools.sh:pmlogger]` — invokes PCP daemon or utility binaries
- `[ctl-tools.sh:rm]` — creates, rotates, or removes filesystem logs/archives/configs
- `[ctl-tools.sh:logger]` — writes operational notices to system/PCP logs
- `[pmiectl.sh:pmie]` — invokes PCP daemon or utility binaries
- `[pmlogctl.sh:pmlogger]` — invokes PCP daemon or utility binaries

## Verification

- Run: `cd qa && ./check`

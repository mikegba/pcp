# pmcheck

## Overview

Performance Co-Pilot daemon/client component (`pmcheck`) implemented in `pmcheck.sh, checkproc.sh`.

## Interface

- `[pmcheck.sh:_report]` — shell function
- `[pmcheck.sh:_report_list]` — shell function
- `[pmcheck.sh:pmgetopt]` — CLI argument parser
- `[pmcheck.sh:getopts]` — CLI argument parser
- `[checkproc.sh:_do_args]` — shell function
- `[checkproc.sh:_ctl_svc]` — shell function
- `[checkproc.sh:_ctl_pmda]` — shell function
- `[checkproc.sh:pmgetopt]` — CLI argument parser
- `[checkproc.sh:getopts]` — CLI argument parser

## Invariants

- `[pmcheck.sh:PCP_DIR]` — requires PCP environment configuration (`pcp.env`) to be sourced
- `[checkproc.sh:PCP_DIR]` — requires PCP environment configuration (`pcp.env`) to be sourced

## Side Effects

- `[pmcheck.sh:rm]` — creates, rotates, or removes filesystem logs/archives/configs
- `[checkproc.sh:pmsignal]` — sends signals to running PCP daemons/processes
- `[checkproc.sh:pmcd]` — invokes PCP daemon or utility binaries
- `[checkproc.sh:rm]` — creates, rotates, or removes filesystem logs/archives/configs

## Verification

- Run: `cd qa && ./check`

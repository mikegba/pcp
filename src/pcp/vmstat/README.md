# vmstat

## Overview

`pcp-vmstat` subcommand utility reporting `vmstat` performance metrics via PMAPI (`pcp-vmstat.sh`).

## Interface

- `[pcp-vmstat.sh:_usage]` — shell function
- `[pcp-vmstat.sh:pmgetopt]` — CLI argument parser
- `[pcp-vmstat.sh:getopts]` — CLI argument parser

## Invariants

- `[pcp-vmstat.sh:PCP_DIR]` — requires PCP environment configuration (`pcp.env`) to be sourced

## Side Effects

- `[pcp-vmstat.sh:rm]` — creates, rotates, or removes filesystem logs/archives/configs

## Verification

- Run: `cd qa && ./check`

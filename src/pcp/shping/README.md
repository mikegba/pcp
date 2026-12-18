# shping

## Overview

`pcp-shping` subcommand utility reporting `shping` performance metrics via PMAPI (`pcp-shping.sh`).

## Interface

- `[pcp-shping.sh:_usage]` — shell function
- `[pcp-shping.sh:pmgetopt]` — CLI argument parser

## Invariants

- `[pcp-shping.sh:PCP_DIR]` — requires PCP environment configuration (`pcp.env`) to be sourced

## Side Effects

- `[pcp-shping.sh:pmprobe]` — invokes PCP daemon or utility binaries
- `[pcp-shping.sh:rm]` — creates, rotates, or removes filesystem logs/archives/configs

## Verification

- Run: `cd qa && ./check`

# summary

## Overview

`pcp-summary` subcommand utility reporting `summary` performance metrics via PMAPI (`pcp-summary.sh`).

## Interface

- `[pcp-summary.sh:quoted]` — shell function
- `[pcp-summary.sh:inst]` — shell function
- `[pcp-summary.sh:pmgetopt]` — CLI argument parser
- `[pcp-summary.sh:getopts]` — CLI argument parser

## Invariants

- `[pcp-summary.sh:PCP_DIR]` — requires PCP environment configuration (`pcp.env`) to be sourced

## Side Effects

- `[pcp-summary.sh:pmcd]` — invokes PCP daemon or utility binaries
- `[pcp-summary.sh:rm]` — creates, rotates, or removes filesystem logs/archives/configs
- `[pcp-summary.sh:logger]` — writes operational notices to system/PCP logs

## Verification

- Run: `cd qa && ./check`

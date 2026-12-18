# pmlogredact

## Overview

PCP archive management and maintenance utility (`pmlogredact`) operating on `pmlogger` archive volumes (`pmlogredact.sh`).

## Interface

- `[pmlogredact.sh:_usage]` — shell function
- `[pmlogredact.sh:getopts]` — CLI argument parser
- `[pmlogredact.sh:pmgetopt]` — CLI argument parser

## Invariants

- `[pmlogredact.sh:PCP_DIR]` — requires PCP environment configuration (`pcp.env`) to be sourced

## Side Effects

- `[pmlogredact.sh:pmlogrewrite]` — invokes PCP daemon or utility binaries
- `[pmlogredact.sh:rm]` — creates, rotates, or removes filesystem logs/archives/configs

## Verification

- Run: `cd qa && ./check`

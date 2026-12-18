# pmsignal

## Overview

Performance Co-Pilot daemon/client component (`pmsignal`) implemented in `pmsignal.sh`.

## Interface

- `[pmsignal.sh:usage]` — shell function
- `[pmsignal.sh:check]` — shell function
- `[pmsignal.sh:pmgetopt]` — CLI argument parser

## Invariants

- `[pmsignal.sh:PCP_DIR]` — requires PCP environment configuration (`pcp.env`) to be sourced

## Side Effects

- `[pmsignal.sh:pmsignal]` — sends signals to running PCP daemons/processes
- `[pmsignal.sh:rm]` — creates, rotates, or removes filesystem logs/archives/configs

## Verification

- Run: `cd qa && ./check`

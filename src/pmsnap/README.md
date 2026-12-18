# pmsnap

## Overview

Performance Co-Pilot daemon/client component (`pmsnap`) implemented in `pmsnap.sh`.

## Interface

- `[pmsnap.sh:serverId]` — shell function
- `[pmsnap.sh:startXvfb]` — shell function
- `[pmsnap.sh:stopXvfb]` — shell function
- `[pmsnap.sh:getopts]` — CLI argument parser

## Invariants

- `[pmsnap.sh:PCP_DIR]` — requires PCP environment configuration (`pcp.env`) to be sourced

## Side Effects

- `[pmsnap.sh:kill]` — sends signals to running PCP daemons/processes
- `[pmsnap.sh:pmlogger]` — invokes PCP daemon or utility binaries
- `[pmsnap.sh:rm]` — creates, rotates, or removes filesystem logs/archives/configs

## Verification

- Run: `cd qa && ./check`

# zimbra

## Overview

Performance Metrics Domain Agent (PMDA) for `zimbra`, collecting and exporting `zimbra` subsystem metrics to `pmcd` (`runaszimbra.c, zimbraprobe.sh`).

## Interface

- `[runaszimbra.c:main]` — CLI entry point

## Invariants

- `[runaszimbra.c:setuid]` — process privilege / identity invariant
- `[zimbraprobe.sh:PCP_DIR]` — requires PCP environment configuration (`pcp.env`) to be sourced

## Side Effects

- `[runaszimbra.c:execv]` — spawns external child processes
- `[zimbraprobe.sh:kill]` — sends signals to running PCP daemons/processes
- `[zimbraprobe.sh:pmcd]` — invokes PCP daemon or utility binaries
- `[zimbraprobe.sh:mv]` — creates, rotates, or removes filesystem logs/archives/configs

## Verification

- Run: `cd qa && ./check`

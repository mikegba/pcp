# pmsearch

## Overview

Performance Co-Pilot daemon/client component (`pmsearch`) implemented in `pmsearch.c, pmsearch_daily.sh`.

## Interface

- `[pmsearch.c:search_flags]` — typedef structure/enum
- `[pmsearch.c:search_data]` — typedef structure/enum
- `[pmsearch.c:main]` — CLI entry point
- `[pmsearch.c:longopts]` — `pmLongOptions` descriptor table
- `[pmsearch.c:opts]` — `pmOptions` descriptor table
- `[pmsearch_daily.sh:_usage]` — shell function
- `[pmsearch_daily.sh:pmgetopt]` — CLI argument parser

## Invariants

- `[pmsearch.c:pmGetOptions]` — CLI option validation invariant
- `[pmsearch_daily.sh:PCP_DIR]` — requires PCP environment configuration (`pcp.env`) to be sourced

## Side Effects

- `[pmsearch.c:execution]` — spawns external child processes
- `[pmsearch_daily.sh:pminfo]` — invokes PCP daemon or utility binaries
- `[pmsearch_daily.sh:rm]` — creates, rotates, or removes filesystem logs/archives/configs

## Verification

- Run: `cd qa && ./check`

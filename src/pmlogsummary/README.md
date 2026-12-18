# pmlogsummary

## Overview

PCP archive management and maintenance utility (`pmlogsummary`) operating on `pmlogger` archive volumes (`pmlogsummary.c, pmdiff.sh`).

## Interface

- `[pmlogsummary.c:instData]` — typedef structure/enum
- `[pmlogsummary.c:aveData]` — typedef structure/enum
- `[pmlogsummary.c:findbin]` — public function
- `[pmlogsummary.c:main]` — CLI entry point
- `[pmlogsummary.c:longopts]` — `pmLongOptions` descriptor table
- `[pmlogsummary.c:opts]` — `pmOptions` descriptor table
- `[pmdiff.sh:_usage]` — shell function
- `[pmdiff.sh:_fix]` — shell function
- `[pmdiff.sh:pmgetopt]` — CLI argument parser

## Invariants

- `[pmlogsummary.c:pmGetOptions]` — CLI option validation invariant
- `[pmlogsummary.c:PM_ERR_EOL]` — PCP error boundary check
- `[pmdiff.sh:PCP_DIR]` — requires PCP environment configuration (`pcp.env`) to be sourced

## Side Effects

- `[pmlogsummary.c:pmLookupName]` — queries or mutates PCP metric context over PMAPI
- `[pmlogsummary.c:open]` — performs local filesystem or procfs/sysfs I/O
- `[pmdiff.sh:pmcd]` — invokes PCP daemon or utility binaries
- `[pmdiff.sh:rm]` — creates, rotates, or removes filesystem logs/archives/configs

## Verification

- Run: `cd qa && ./check`

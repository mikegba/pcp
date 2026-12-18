# pmlogmv

## Overview

PCP archive management and maintenance utility (`pmlogmv`) operating on `pmlogger` archive volumes (`pmlogmv.c, pmlogmv.sh`).

## Interface

- `[pmlogmv.c:do_checksum]` — public function
- `[pmlogmv.c:main]` — CLI entry point
- `[pmlogmv.c:longopts_mvcp]` — `pmLongOptions` descriptor table
- `[pmlogmv.c:opts_mvcp]` — `pmOptions` descriptor table
- `[pmlogmv.c:longopts_ls]` — `pmLongOptions` descriptor table
- `[pmlogmv.c:opts_ls]` — `pmOptions` descriptor table
- `[pmlogmv.sh:_usage]` — shell function
- `[pmlogmv.sh:_get_part]` — shell function
- `[pmlogmv.sh:_cleanup]` — shell function
- `[pmlogmv.sh:_count_links]` — shell function
- `[pmlogmv.sh:pmgetopt]` — CLI argument parser

## Invariants

- `[pmlogmv.c:pmGetOptions]` — CLI option validation invariant
- `[pmlogmv.sh:PCP_DIR]` — requires PCP environment configuration (`pcp.env`) to be sourced

## Side Effects

- `[pmlogmv.c:pmNewContext]` — queries or mutates PCP metric context over PMAPI
- `[pmlogmv.c:rename]` — performs local filesystem or procfs/sysfs I/O
- `[pmlogmv.c:system]` — spawns external child processes
- `[pmlogmv.c:signal]` — installs process signal handlers
- `[pmlogmv.sh:rm]` — creates, rotates, or removes filesystem logs/archives/configs

## Verification

- Run: `cd qa && ./check`

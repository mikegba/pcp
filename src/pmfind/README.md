# pmfind

## Overview

Performance Co-Pilot daemon/client component (`pmfind`) implemented in `source.h, pmfind.c, nosource.c, pmfind_check.sh`.

## Interface

- `[source.h:source_discovery]` — public declaration
- `[pmfind.c:main]` — CLI entry point
- `[pmfind.c:longopts]` — `pmLongOptions` descriptor table
- `[pmfind.c:opts]` — `pmOptions` descriptor table
- `[nosource.c:source_discovery]` — public function
- `[pmfind_check.sh:_cleanup]` — shell function
- `[pmfind_check.sh:_error]` — shell function
- `[pmfind_check.sh:_debug]` — shell function
- `[pmfind_check.sh:pmgetopt]` — CLI argument parser
- `[source.c:context_t]` — typedef structure/enum
- `[source.c:sources_t]` — typedef structure/enum
- `[source.c:source_discovery]` — public function

## Invariants

- `[pmfind.c:pmGetOptions]` — CLI option validation invariant
- `[pmfind_check.sh:PCP_DIR]` — requires PCP environment configuration (`pcp.env`) to be sourced

## Side Effects

- `[pmfind.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[pmfind.c:signal]` — installs process signal handlers
- `[pmfind_check.sh:pmie]` — invokes PCP daemon or utility binaries
- `[pmfind_check.sh:rm]` — creates, rotates, or removes filesystem logs/archives/configs

## Verification

- Run: `cd qa && ./check`

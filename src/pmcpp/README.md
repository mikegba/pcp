# pmcpp

## Overview

Performance Co-Pilot daemon/client component (`pmcpp`) implemented in `pmcpp.c`.

## Interface

- `[pmcpp.c:macro_t]` — typedef structure/enum
- `[pmcpp.c:incdir_t]` — typedef structure/enum
- `[pmcpp.c:openfile]` — public function
- `[pmcpp.c:main]` — CLI entry point
- `[pmcpp.c:longopts]` — `pmLongOptions` descriptor table
- `[pmcpp.c:opts]` — `pmOptions` descriptor table

## Invariants

- `[pmcpp.c:pmgetopt_r]` — CLI option validation invariant

## Side Effects

- `[pmcpp.c:fopen]` — performs local filesystem or procfs/sysfs I/O
- `[pmcpp.c:popen]` — spawns external child processes
- `[pmcpp.c:signal]` — installs process signal handlers

## Verification

- Run: `cd qa && ./check`

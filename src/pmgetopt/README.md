# pmgetopt

## Overview

Performance Co-Pilot daemon/client component (`pmgetopt`) implemented in `pmgetopt.c`.

## Interface

- `[pmgetopt.c:main]` — CLI entry point
- `[pmgetopt.c:text]` — `pmLongOptions` descriptor table
- `[pmgetopt.c:stock]` — `pmLongOptions` descriptor table
- `[pmgetopt.c:option]` — `pmLongOptions` descriptor table
- `[pmgetopt.c:longopts]` — `pmLongOptions` descriptor table
- `[pmgetopt.c:localopts]` — `pmOptions` descriptor table
- `[pmgetopt.c:opts]` — `pmOptions` descriptor table

## Invariants

- `[pmgetopt.c:getopt]` — CLI option validation invariant

## Side Effects

- `[pmgetopt.c:fopen]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

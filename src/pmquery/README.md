# pmquery

## Overview

Performance Co-Pilot daemon/client component (`pmquery`) implemented in `pmquery.h, main.cpp, pmquery.cpp`.

## Interface

- `[pmquery.h:PmQuery]` — data structure / class definition
- `[pmquery.h:QueryButton]` — data structure / class definition
- `[main.cpp:getoption]` — public function
- `[main.cpp:catoption]` — public function
- `[main.cpp:getoptions]` — public function
- `[main.cpp:main]` — CLI entry point
- `[pmquery.cpp:nomem]` — module function

## Invariants

- None

## Side Effects

- `[pmquery.h:connect]` — performs network / IPC socket I/O
- `[main.cpp:open]` — performs local filesystem or procfs/sysfs I/O
- `[pmquery.cpp:connect]` — performs network / IPC socket I/O

## Verification

- Run: `cd qa && ./check`

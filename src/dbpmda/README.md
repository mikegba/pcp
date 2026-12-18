# dbpmda

## Overview

Intermediate blueprint grouping `src/dbpmda` subdirectories (src) within Performance Co-Pilot.

## Subdirectories & Boundaries

- `src`: [`./src/README.md`](./src/README.md) - Interactive PMDA debugger (`dbpmda`) for exercising DSO and daemon PMDAs over PMAPI/PDU interfaces without `pmcd` (`dbpmda.c, dso.c, pmda.c`).

## Interface

- From `./src/`: `[dbpmda.h:param_t]` — typedef structure/enum
- From `./src/`: `[dbpmda.h:NO_CONN]` — macro / constant definition
- From `./src/`: `[dbpmda.h:CONN_DSO]` — macro / constant definition

## Invariants

- From `./src/`: `[dbpmda.c:pmgetopt_r]` — CLI option validation invariant
- From `./src/`: `[dso.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant

## Side Effects

- From `./src/`: `[lex.h:write]` — performs local filesystem or procfs/sysfs I/O
- From `./src/`: `[pmda.c:socket]` — performs network / IPC socket I/O

## Verification

- Run: `cd qa && ./check`

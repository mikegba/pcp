# mailq

## Overview

Performance Metrics Domain Agent (PMDA) for `mailq`, collecting and exporting `mailq` subsystem metrics to `pmcd` (`mailq.c`).

## Interface

- `[mailq.c:histo_t]` — typedef structure/enum
- `[mailq.c:mailq_init]` — public function
- `[mailq.c:main]` — CLI entry point
- `[mailq.c:indomtab]` — `pmdaIndom` descriptor table
- `[mailq.c:metrictab]` — `pmdaMetric` descriptor table
- `[mailq.c:longopts]` — `pmLongOptions` descriptor table

## Invariants

- `[mailq.c:PM_ERR_INST]` — PCP error boundary check
- `[mailq.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant

## Side Effects

- `[mailq.c:pmdaDaemon]` — registers PMDA with PMCD and processes metric fetch/instance PDUs

## Verification

- Run: `cd qa && ./check`

# trivial

## Overview

Performance Metrics Domain Agent (PMDA) for `trivial`, collecting and exporting `trivial` subsystem metrics to `pmcd` (`trivial.c`).

## Interface

- `[trivial.c:trivial_init]` — public function
- `[trivial.c:main]` — CLI entry point
- `[trivial.c:metrictab]` — `pmdaMetric` descriptor table
- `[trivial.c:longopts]` — `pmLongOptions` descriptor table

## Invariants

- `[trivial.c:PM_ERR_PMID]` — PCP error boundary check
- `[trivial.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant

## Side Effects

- `[trivial.c:pmdaDSO]` — registers PMDA with PMCD and processes metric fetch/instance PDUs

## Verification

- Run: `cd qa && ./check`

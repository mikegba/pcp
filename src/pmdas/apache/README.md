# apache

## Overview

Performance Metrics Domain Agent (PMDA) for `apache`, collecting and exporting `apache` subsystem metrics to `pmcd` (`apache.c`).

## Interface

- `[apache.c:apache_init]` — public function
- `[apache.c:main]` — CLI entry point
- `[apache.c:longopts]` — `pmLongOptions` descriptor table
- `[apache.c:metrictab]` — `pmdaMetric` descriptor table

## Invariants

- `[apache.c:PM_ERR_AGAIN]` — PCP error boundary check
- `[apache.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant

## Side Effects

- `[apache.c:pmdaDaemon]` — registers PMDA with PMCD and processes metric fetch/instance PDUs

## Verification

- Run: `cd qa && ./check`

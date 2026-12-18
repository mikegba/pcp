# pmimport

## Overview

Performance Metrics Domain Agent (PMDA) for `pmimport`, collecting and exporting `pmimport` subsystem metrics to `pmcd` (`pmda_pmimport.c`).

## Interface

- `[pmda_pmimport.c:pmimport_t]` — typedef structure/enum
- `[pmda_pmimport.c:pmimport_init]` — public function
- `[pmda_pmimport.c:indomtab]` — `pmdaIndom` descriptor table
- `[pmda_pmimport.c:metrictab]` — `pmdaMetric` descriptor table

## Invariants

- `[pmda_pmimport.c:PM_ERR_PMID]` — PCP error boundary check
- `[pmda_pmimport.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant

## Side Effects

- `[pmda_pmimport.c:pmdaDSO]` — registers PMDA with PMCD and processes metric fetch/instance PDUs
- `[pmda_pmimport.c:readdir]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

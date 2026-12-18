# sendmail

## Overview

Performance Metrics Domain Agent (PMDA) for `sendmail`, collecting and exporting `sendmail` subsystem metrics to `pmcd` (`sendmail.c`).

## Interface

- `[sendmail.c:smstat_s]` — data structure / class definition
- `[sendmail.c:sendmail_init]` — public function
- `[sendmail.c:main]` — CLI entry point
- `[sendmail.c:indomtab]` — `pmdaIndom` descriptor table
- `[sendmail.c:metrictab]` — `pmdaMetric` descriptor table
- `[sendmail.c:longopts]` — `pmLongOptions` descriptor table

## Invariants

- `[sendmail.c:PM_ERR_PMID]` — PCP error boundary check
- `[sendmail.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant

## Side Effects

- `[sendmail.c:pmdaDaemon]` — registers PMDA with PMCD and processes metric fetch/instance PDUs
- `[sendmail.c:open]` — performs local filesystem or procfs/sysfs I/O
- `[sendmail.c:mmap]` — maps or mutates shared memory segments

## Verification

- Run: `cd qa && ./check`

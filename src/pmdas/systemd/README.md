# systemd

## Overview

Performance Metrics Domain Agent (PMDA) for `systemd`, collecting and exporting `systemd` subsystem metrics to `pmcd` (`systemd.c`).

## Interface

- `[systemd.c:uid_gid_tuple]` — data structure / class definition
- `[systemd.c:systemd_shutdown]` — public function
- `[systemd.c:my_sd_journal_get_data]` — public function
- `[systemd.c:systemd_refresh]` — public function
- `[systemd.c:systemd_journal_event_filter]` — public function
- `[systemd.c:systemd_journal_event_filter_release]` — public function
- `[systemd.c:systemd_journal_decoder]` — public function
- `[systemd.c:enlarge_ctxtab]` — public function
- `[systemd.c:systemd_init]` — public function
- `[systemd.c:systemdMain]` — public function
- `[systemd.c:main]` — CLI entry point
- `[systemd.c:metrictab]` — `pmdaMetric` descriptor table

## Invariants

- `[systemd.c:assert]` — runtime assertion invariant
- `[systemd.c:PM_ERR_PMID]` — PCP error boundary check
- `[systemd.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant

## Side Effects

- `[systemd.c:pmdaDaemon]` — registers PMDA with PMCD and processes metric fetch/instance PDUs
- `[systemd.c:write]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

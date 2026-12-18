# docker

## Overview

Performance Metrics Domain Agent (PMDA) for `docker`, collecting and exporting `docker` subsystem metrics to `pmcd` (`docker.c`).

## Interface

- `[docker.c:http_data]` — typedef structure/enum
- `[docker.c:docker_init]` — public function
- `[docker.c:main]` — CLI entry point
- `[docker.c:docker_indomtab]` — `pmdaIndom` descriptor table
- `[docker.c:metrictab]` — `pmdaMetric` descriptor table
- `[docker.c:longopts]` — `pmLongOptions` descriptor table

## Invariants

- `[docker.c:pthread_mutex_lock]` — thread-safety synchronization invariant
- `[docker.c:PM_ERR_PMID]` — PCP error boundary check
- `[docker.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant

## Side Effects

- `[docker.c:pmdaDSO]` — registers PMDA with PMCD and processes metric fetch/instance PDUs
- `[docker.c:__pmSendError]` — performs network / IPC socket I/O
- `[docker.c:readdir]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

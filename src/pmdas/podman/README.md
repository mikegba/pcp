# podman

## Overview

Performance Metrics Domain Agent (PMDA) for `podman`, collecting and exporting `podman` subsystem metrics to `pmcd` (`podman.h, podman.c, pmda.c`).

## Interface

- `[podman.h:container_info_t]` — typedef structure/enum
- `[podman.h:container_stats_t]` — typedef structure/enum
- `[podman.h:state_flags_t]` — typedef structure/enum
- `[podman.h:container_t]` — typedef structure/enum
- `[podman.h:pod_info_t]` — typedef structure/enum
- `[podman.h:pod_t]` — typedef structure/enum
- `[podman.h:container_stats_e]` — typedef structure/enum
- `[podman.h:container_info_e]` — typedef structure/enum
- `[podman.h:pod_info_e]` — typedef structure/enum
- `[podman.h:INDOM]` — macro / constant definition
- `[podman.h:podman_refresh]` — public declaration
- `[podman.h:podman_strings_lookup]` — public declaration
- `[podman.h:podman_strings_insert]` — public declaration
- `[podman.h:podman_parse_init]` — public declaration
- `[podman.h:podman_parse_end]` — public declaration
- `[podman.c:container_stats_parser_t]` — typedef structure/enum
- `[podman.c:container_info_parser_t]` — typedef structure/enum
- `[podman.c:pod_info_parser_t]` — typedef structure/enum
- `[podman.c:podman_parse_init]` — public function
- `[podman.c:podman_parse_end]` — public function

## Invariants

- `[pmda.c:PM_ERR_INST]` — PCP error boundary check
- `[pmda.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant

## Side Effects

- `[podman.c:socket]` — performs network / IPC socket I/O
- `[podman.c:readdir]` — performs local filesystem or procfs/sysfs I/O
- `[pmda.c:pmdaDSO]` — registers PMDA with PMCD and processes metric fetch/instance PDUs

## Verification

- Run: `cd qa && ./check`

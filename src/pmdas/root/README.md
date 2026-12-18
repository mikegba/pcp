# root

## Overview

Performance Metrics Domain Agent (PMDA) for `root`, collecting and exporting `root` subsystem metrics to `pmcd` (`docker.h, lxc.h, podman.h, root.h`).

## Interface

- `[docker.h:docker_setup]` — public declaration
- `[docker.h:docker_indom_changed]` — public declaration
- `[docker.h:docker_insts_refresh]` — public declaration
- `[docker.h:docker_value_refresh]` — public declaration
- `[docker.h:docker_name_matching]` — public declaration
- `[lxc.h:lxc_setup]` — public declaration
- `[lxc.h:lxc_indom_changed]` — public declaration
- `[lxc.h:lxc_insts_refresh]` — public declaration
- `[lxc.h:lxc_value_refresh]` — public declaration
- `[lxc.h:lxc_name_matching]` — public declaration
- `[podman.h:podman_setup]` — public declaration
- `[podman.h:podman_indom_changed]` — public declaration
- `[podman.h:podman_insts_refresh]` — public declaration
- `[podman.h:podman_value_refresh]` — public declaration
- `[podman.h:podman_name_matching]` — public declaration
- `[root.h:container_engine_t]` — typedef structure/enum
- `[root.h:container_t]` — typedef structure/enum
- `[root.h:void]` — public declaration
- `[root.h:int]` — public declaration
- `[root.h:root_stat_time_differs]` — public declaration

## Invariants

- `[root.c:PM_ERR_INST]` — PCP error boundary check
- `[root.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant
- `[root.c:getuid]` — process privilege / identity invariant
- `[docker.c:PM_ERR_AGAIN]` — PCP error boundary check
- `[podman.c:PM_ERR_AGAIN]` — PCP error boundary check

## Side Effects

- `[root.c:pmdaDaemon]` — registers PMDA with PMCD and processes metric fetch/instance PDUs
- `[root.c:socket]` — performs network / IPC socket I/O
- `[root.c:unlink]` — performs local filesystem or procfs/sysfs I/O
- `[agent.c:fork]` — spawns external child processes
- `[docker.c:readdir]` — performs local filesystem or procfs/sysfs I/O
- `[lxc.c:readdir]` — performs local filesystem or procfs/sysfs I/O
- `[podman.c:readdir]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

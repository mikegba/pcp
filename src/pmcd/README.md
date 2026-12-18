# pmcd

## Overview

Performance Metrics Collection Daemon (`pmcd`) top-level directory containing shared PMDA installation/removal procedures (`pmdaproc.sh`), service lifecycle scripts (`rc-proc.sh`), and the core daemon implementation in `./src/`.

## Interface

- `[pmdaproc.sh:pmdaSetup]` — shell function
- `[pmdaproc.sh:pmdaChooseConfigFile]` — shell function
- `[pmdaproc.sh:pmdaInstall]` — shell function
- `[pmdaproc.sh:pmdaRemove]` — shell function
- `[rc-proc.sh:is_chkconfig_on]` — shell function
- `[rc-proc.sh:chkconfig_on]` — shell function
- `[rc-proc.sh:chkconfig_off]` — shell function
- `[rc-proc.sh:chkconfig_on_msg]` — shell function
- `[rc-proc.sh:mkdir_and_chown]` — shell function
- `[rc-proc.sh:migrate_pid_service]` — shell function
- `[rc-proc.sh:check_enabled]` — shell function
- `src`: [`./src/README.md`](./src/README.md) - Implements the Performance Metrics Collection Daemon (`pmcd`), accepting client network and Unix socket connections, enforcing host/user/group access controls, managing DSO/pipe/socket PMDAs, and multiplexing PMAPI PDUs between clients and domain agents.

## Invariants

- `[pmdaproc.sh:PCP_DIR]` — requires PCP environment configuration (`pcp.env`) to be sourced
- `[rc-proc.sh:PCP_DIR]` — requires PCP environment configuration (`pcp.env`) to be sourced

## Side Effects

- `[pmdaproc.sh:pmsignal]` — sends signals to running PCP daemons/processes
- `[pmdaproc.sh:pmcd]` — invokes PCP daemon or utility binaries
- `[pmdaproc.sh:rm]` — creates, rotates, or removes filesystem logs/archives/configs
- `[pmdaproc.sh:pmpost]` — writes operational notices to system/PCP logs
- `[rc-proc.sh:kill]` — sends signals to running PCP daemons/processes
- `[rc-proc.sh:pmcd]` — invokes PCP daemon or utility binaries
- `[rc-proc.sh:rm]` — creates, rotates, or removes filesystem logs/archives/configs

## Verification

- Run: `cd qa && ./check`

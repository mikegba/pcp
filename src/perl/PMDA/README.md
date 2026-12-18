# PMDA

## Overview

Perl XS bindings (`PCP::PMDA`) and C helper routines (`local.c`, `cvalue.c`, `local.h`) for authoring Performance Metrics Domain Agents in Perl.

## Interface

- `[local.h:timers_t]` — typedef structure/enum
- `[local.h:file_type_t]` — typedef structure/enum
- `[local.h:pipe_data_t]` — typedef structure/enum
- `[local.h:tail_data_t]` — typedef structure/enum
- `[local.h:sock_data_t]` — typedef structure/enum
- `[local.h:me]` — typedef structure/enum
- `[local.h:timer_callback]` — public declaration
- `[local.h:input_callback]` — public declaration
- `[local.h:local_install]` — public declaration
- `[local.h:local_strdup_suffix]` — public declaration
- `[local.h:local_strdup_prefix]` — public declaration
- `[local.h:local_user]` — public declaration
- `[local.h:local_timer]` — public declaration
- `[local.h:local_timer_get_cookie]` — public declaration
- `[local.h:local_timer_get_callback]` — public declaration
- `[cvalue.c:ids]` — public function
- `[cvalue.c:units]` — public function
- `[cvalue.c:extraunits]` — public function
- `[cvalue.c:defines]` — public function
- `[cvalue.c:main]` — CLI entry point

## Invariants

- `[local.h:pmdaInterface]` — PMDA domain and interface version negotiation invariant
- `[cvalue.c:PM_ERR_GENERIC]` — PCP error boundary check
- `[local.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant

## Side Effects

- `[local.c:open]` — performs local filesystem or procfs/sysfs I/O
- `[local.c:signal]` — installs process signal handlers

## Verification

- Run: `cd qa && ./check`

# bpftrace

## Overview

Submodule `bpftrace` for the `bpftrace` PMDA (`__init__.py, cluster.py, models.py, parser.py`).

## Interface

- `[cluster.py:Consts]` — Python class
- `[cluster.py:Script]` — Python class
- `[cluster.py:BPFtraceCluster]` — Python class
- `[cluster.py:__init__]` — function/method
- `[cluster.py:normalize_variable_name]` — function/method
- `[cluster.py:register_metrics]` — function/method
- `[cluster.py:deregister_metrics]` — function/method
- `[cluster.py:label]` — function/method
- `[cluster.py:instance_name_sorting_key]` — function/method
- `[cluster.py:sort_key]` — function/method
- `[cluster.py:refresh_callback]` — function/method
- `[cluster.py:fetch_callback]` — function/method
- `[models.py:BPFtraceError]` — Python class
- `[models.py:MetricType]` — Python class
- `[models.py:VariableDefinition]` — Python class
- `[models.py:ScriptMetadata]` — Python class
- `[models.py:Status]` — Python class
- `[models.py:State]` — Python class
- `[models.py:Script]` — Python class
- `[models.py:ScriptEncoder]` — Python class

## Invariants

- `[cluster.py:PMDA]` — enforces PMDA domain and metric descriptor schema
- `[cluster.py:PM_ERR_VALUE]` — validates metric/configuration bounds and raises error on invalid state
- `[pmda.py:PMDA]` — enforces PMDA domain and metric descriptor schema
- `[pmda.py:KeyError]` — validates metric/configuration bounds and raises error on invalid state
- `[process_manager.py:Lock]` — enforces thread synchronization invariant
- `[process_manager.py:ValueError]` — validates metric/configuration bounds and raises error on invalid state
- `[service.py:PMDA]` — enforces PMDA domain and metric descriptor schema
- `[uncached_indom.py:PMDA]` — enforces PMDA domain and metric descriptor schema

## Side Effects

- `[pmda.py:pmContext]` — opens PMAPI context to fetch live or archive metrics
- `[pmda.py:connect_pmcd]` — connects to PMCD and serves PMDA metric requests
- `[pmda.py:requests]` — performs network / HTTP I/O
- `[pmda.py:open]` — reads or writes local files
- `[process_manager.py:subprocess]` — spawns external commands
- `[process_manager.py:open]` — reads or writes local files
- `[utils.py:subprocess]` — spawns external commands

## Verification

- Run: `cd qa && ./check`

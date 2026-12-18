# pcp

## Overview

Pure-Python `pcp` package (`pmapi.py`, `pmda.py`, `mmv.py`, `pmi.py`, `pmgui.py`, `pmcc.py`, `pmconfig.py`) providing ctypes/C-extension wrappers around `libpcp`, `libpcp_pmda`, `libpcp_mmv`, `libpcp_import`, and `libpcp_gui`.

## Interface

- `[__init__.py:_DLL_DIR_HANDLES]` — module constant/configuration
- `[mmv.py:mmv_instance]` — Python class
- `[mmv.py:mmv_indom]` — Python class
- `[mmv.py:mmv_metric]` — Python class
- `[mmv.py:MemoryMappedValues]` — Python class
- `[mmv.py:__init__]` — function/method
- `[mmv.py:set_instances]` — function/method
- `[mmv.py:start]` — function/method
- `[mmv.py:stop]` — function/method
- `[mmv.py:restart]` — function/method
- `[mmv.py:started]` — function/method
- `[mmv.py:add_indoms]` — function/method
- `[mmv.py:add_indom]` — function/method
- `[pmapi.py:pmErr]` — Python class
- `[pmapi.py:pmUsageErr]` — Python class
- `[pmapi.py:timeval]` — Python class
- `[pmapi.py:timespec]` — Python class
- `[pmapi.py:tm]` — Python class
- `[pmapi.py:pmAtomValue]` — Python class
- `[pmapi.py:pmUnits]` — Python class

## Invariants

- `[pmapi.py:pmOptions]` — validates CLI options and metric arguments
- `[pmapi.py:PMDA]` — enforces PMDA domain and metric descriptor schema
- `[pmapi.py:pmErr]` — validates metric/configuration bounds and raises error on invalid state
- `[pmcc.py:pmErr]` — validates metric/configuration bounds and raises error on invalid state
- `[pmconfig.py:ValueError]` — validates metric/configuration bounds and raises error on invalid state
- `[pmda.py:PMDA]` — enforces PMDA domain and metric descriptor schema
- `[pmda.py:pmErr]` — validates metric/configuration bounds and raises error on invalid state
- `[pmgui.py:pmErr]` — validates metric/configuration bounds and raises error on invalid state
- `[pmi.py:KeyError]` — validates metric/configuration bounds and raises error on invalid state

## Side Effects

- `[pmapi.py:pmContext]` — opens PMAPI context to fetch live or archive metrics
- `[pmcc.py:pmContext]` — opens PMAPI context to fetch live or archive metrics
- `[pmconfig.py:pmContext]` — opens PMAPI context to fetch live or archive metrics
- `[pmda.py:pmContext]` — opens PMAPI context to fetch live or archive metrics
- `[pmda.py:connect_pmcd]` — connects to PMCD and serves PMDA metric requests
- `[pmda.py:requests]` — performs network / HTTP I/O

## Verification

- Run: `cd qa && ./check`

# pcp2xlsx

## Overview

Metric export utility (`pcp2xlsx`) streaming live or archived PCP performance metrics to `xlsx` (`pcp2xlsx.py`).

## Interface

- `[pcp2xlsx.py:PCP2XLSX]` — Python class
- `[pcp2xlsx.py:__init__]` — function/method
- `[pcp2xlsx.py:options]` — function/method
- `[pcp2xlsx.py:option_override]` — function/method
- `[pcp2xlsx.py:option]` — function/method
- `[pcp2xlsx.py:connect]` — function/method
- `[pcp2xlsx.py:validate_config]` — function/method
- `[pcp2xlsx.py:execute]` — function/method
- `[pcp2xlsx.py:report]` — function/method
- `[pcp2xlsx.py:write_header]` — function/method
- `[pcp2xlsx.py:write_xlsx]` — function/method
- `[pcp2xlsx.py:cell_str]` — function/method
- `[pcp2xlsx.py:write_cell]` — function/method
- `[pcp2xlsx.py:finalize]` — function/method

## Invariants

- `[pcp2xlsx.py:pmOptions]` — validates CLI options and metric arguments
- `[pcp2xlsx.py:PMDA]` — enforces PMDA domain and metric descriptor schema
- `[pcp2xlsx.py:pmErr]` — validates metric/configuration bounds and raises error on invalid state

## Side Effects

- `[pcp2xlsx.py:pmfg]` — opens PMAPI context to fetch live or archive metrics

## Verification

- Run: `cd qa && ./check`

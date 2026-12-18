# pcp2graphite

## Overview

Metric export utility (`pcp2graphite`) streaming live or archived PCP performance metrics to `graphite` (`pcp2graphite.py`).

## Interface

- `[pcp2graphite.py:PCP2Graphite]` — Python class
- `[pcp2graphite.py:__init__]` — function/method
- `[pcp2graphite.py:options]` — function/method
- `[pcp2graphite.py:option_override]` — function/method
- `[pcp2graphite.py:option]` — function/method
- `[pcp2graphite.py:connect]` — function/method
- `[pcp2graphite.py:validate_config]` — function/method
- `[pcp2graphite.py:execute]` — function/method
- `[pcp2graphite.py:report]` — function/method
- `[pcp2graphite.py:write_header]` — function/method
- `[pcp2graphite.py:write_graphite]` — function/method
- `[pcp2graphite.py:sanitize_name_indom]` — function/method
- `[pcp2graphite.py:finalize]` — function/method

## Invariants

- `[pcp2graphite.py:pmOptions]` — validates CLI options and metric arguments
- `[pcp2graphite.py:PMDA]` — enforces PMDA domain and metric descriptor schema
- `[pcp2graphite.py:pmErr]` — validates metric/configuration bounds and raises error on invalid state

## Side Effects

- `[pcp2graphite.py:pmfg]` — opens PMAPI context to fetch live or archive metrics
- `[pcp2graphite.py:socket]` — performs network / HTTP I/O

## Verification

- Run: `cd qa && ./check`

# pcp2openmetrics

## Overview

Metric export utility (`pcp2openmetrics`) streaming live or archived PCP performance metrics to `openmetrics` (`pcp2openmetrics.py`).

## Interface

- `[pcp2openmetrics.py:PCP2OPENMETRICS]` — Python class
- `[pcp2openmetrics.py:__init__]` — function/method
- `[pcp2openmetrics.py:options]` — function/method
- `[pcp2openmetrics.py:option_override]` — function/method
- `[pcp2openmetrics.py:option]` — function/method
- `[pcp2openmetrics.py:connect]` — function/method
- `[pcp2openmetrics.py:validate_config]` — function/method
- `[pcp2openmetrics.py:execute]` — function/method
- `[pcp2openmetrics.py:report]` — function/method
- `[pcp2openmetrics.py:write_openmetrics]` — function/method
- `[pcp2openmetrics.py:get_type_string]` — function/method
- `[pcp2openmetrics.py:openmetrics_name]` — function/method
- `[pcp2openmetrics.py:openmetrics_type]` — function/method
- `[pcp2openmetrics.py:openmetrics_labels]` — function/method
- `[pcp2openmetrics.py:finalize]` — function/method

## Invariants

- `[pcp2openmetrics.py:pmOptions]` — validates CLI options and metric arguments
- `[pcp2openmetrics.py:PMDA]` — enforces PMDA domain and metric descriptor schema
- `[pcp2openmetrics.py:pmErr]` — validates metric/configuration bounds and raises error on invalid state

## Side Effects

- `[pcp2openmetrics.py:pmfg]` — opens PMAPI context to fetch live or archive metrics
- `[pcp2openmetrics.py:requests]` — performs network / HTTP I/O
- `[pcp2openmetrics.py:open]` — reads or writes local files

## Verification

- Run: `cd qa && ./check`

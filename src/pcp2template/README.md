# pcp2template

## Overview

Metric export utility (`pcp2template`) streaming live or archived PCP performance metrics to `template` (`pcp2template.py`).

## Interface

- `[pcp2template.py:PCP2XXX]` — Python class
- `[pcp2template.py:__init__]` — function/method
- `[pcp2template.py:options]` — function/method
- `[pcp2template.py:option_override]` — function/method
- `[pcp2template.py:option]` — function/method
- `[pcp2template.py:connect]` — function/method
- `[pcp2template.py:validate_config]` — function/method
- `[pcp2template.py:execute]` — function/method
- `[pcp2template.py:report]` — function/method
- `[pcp2template.py:write_header]` — function/method
- `[pcp2template.py:write_XXX]` — function/method
- `[pcp2template.py:finalize]` — function/method

## Invariants

- `[pcp2template.py:pmOptions]` — validates CLI options and metric arguments
- `[pcp2template.py:PMDA]` — enforces PMDA domain and metric descriptor schema
- `[pcp2template.py:pmErr]` — validates metric/configuration bounds and raises error on invalid state

## Side Effects

- `[pcp2template.py:pmfg]` — opens PMAPI context to fetch live or archive metrics
- `[pcp2template.py:open]` — reads or writes local files

## Verification

- Run: `cd qa && ./check`

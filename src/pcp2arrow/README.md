# pcp2arrow

## Overview

Metric export utility (`pcp2arrow`) streaming live or archived PCP performance metrics to `arrow` (`pcp2arrow.py`).

## Interface

- `[pcp2arrow.py:PCP2ARROW]` — Python class
- `[pcp2arrow.py:__init__]` — function/method
- `[pcp2arrow.py:options]` — function/method
- `[pcp2arrow.py:option_override]` — function/method
- `[pcp2arrow.py:option]` — function/method
- `[pcp2arrow.py:configure]` — function/method
- `[pcp2arrow.py:execute]` — function/method
- `[pcp2arrow.py:execute_raw]` — function/method
- `[pcp2arrow.py:lookup_indom]` — function/method
- `[pcp2arrow.py:lookup_patype]` — function/method
- `[pcp2arrow.py:create_schema]` — function/method
- `[pcp2arrow.py:append]` — function/method
- `[pcp2arrow.py:flush]` — function/method

## Invariants

- `[pcp2arrow.py:pmOptions]` — validates CLI options and metric arguments
- `[pcp2arrow.py:PMDA]` — enforces PMDA domain and metric descriptor schema
- `[pcp2arrow.py:pmErr]` — validates metric/configuration bounds and raises error on invalid state

## Side Effects

- `[pcp2arrow.py:pmfg]` — opens PMAPI context to fetch live or archive metrics

## Verification

- Run: `cd qa && ./check`

# pcp2opentelemetry

## Overview

Metric export utility (`pcp2opentelemetry`) streaming live or archived PCP performance metrics to `opentelemetry` (`pcp2opentelemetry.py`).

## Interface

- `[pcp2opentelemetry.py:PCP2OPENTELEMETRY]` — Python class
- `[pcp2opentelemetry.py:__init__]` — function/method
- `[pcp2opentelemetry.py:options]` — function/method
- `[pcp2opentelemetry.py:option_override]` — function/method
- `[pcp2opentelemetry.py:option]` — function/method
- `[pcp2opentelemetry.py:connect]` — function/method
- `[pcp2opentelemetry.py:validate_config]` — function/method
- `[pcp2opentelemetry.py:execute]` — function/method
- `[pcp2opentelemetry.py:report]` — function/method
- `[pcp2opentelemetry.py:write_opentelemetry]` — function/method
- `[pcp2opentelemetry.py:attribute_converter]` — function/method
- `[pcp2opentelemetry.py:resource_attributes]` — function/method
- `[pcp2opentelemetry.py:scope_function]` — function/method
- `[pcp2opentelemetry.py:unit_function]` — function/method
- `[pcp2opentelemetry.py:UCUM_space_prefix]` — function/method

## Invariants

- `[pcp2opentelemetry.py:pmOptions]` — validates CLI options and metric arguments
- `[pcp2opentelemetry.py:PMDA]` — enforces PMDA domain and metric descriptor schema
- `[pcp2opentelemetry.py:pmErr]` — validates metric/configuration bounds and raises error on invalid state

## Side Effects

- `[pcp2opentelemetry.py:pmfg]` — opens PMAPI context to fetch live or archive metrics
- `[pcp2opentelemetry.py:requests]` — performs network / HTTP I/O
- `[pcp2opentelemetry.py:open]` — reads or writes local files

## Verification

- Run: `cd qa && ./check`

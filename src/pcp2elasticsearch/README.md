# pcp2elasticsearch

## Overview

Metric export utility (`pcp2elasticsearch`) streaming live or archived PCP performance metrics to `elasticsearch` (`pcp2elasticsearch.py`).

## Interface

- `[pcp2elasticsearch.py:pcp2elasticsearch]` — Python class
- `[pcp2elasticsearch.py:__init__]` — function/method
- `[pcp2elasticsearch.py:options]` — function/method
- `[pcp2elasticsearch.py:option_override]` — function/method
- `[pcp2elasticsearch.py:option]` — function/method
- `[pcp2elasticsearch.py:connect]` — function/method
- `[pcp2elasticsearch.py:setup_urllib]` — function/method
- `[pcp2elasticsearch.py:validate_config]` — function/method
- `[pcp2elasticsearch.py:execute]` — function/method
- `[pcp2elasticsearch.py:report]` — function/method
- `[pcp2elasticsearch.py:write_header]` — function/method
- `[pcp2elasticsearch.py:write_es]` — function/method
- `[pcp2elasticsearch.py:finalize]` — function/method

## Invariants

- `[pcp2elasticsearch.py:pmOptions]` — validates CLI options and metric arguments
- `[pcp2elasticsearch.py:PMDA]` — enforces PMDA domain and metric descriptor schema
- `[pcp2elasticsearch.py:pmErr]` — validates metric/configuration bounds and raises error on invalid state

## Side Effects

- `[pcp2elasticsearch.py:pmfg]` — opens PMAPI context to fetch live or archive metrics
- `[pcp2elasticsearch.py:urllib]` — performs network / HTTP I/O

## Verification

- Run: `cd qa && ./check`

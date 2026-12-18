# zoneinfo

## Overview

`pcp-zoneinfo` subcommand utility reporting `zoneinfo` performance metrics via PMAPI (`pcp-zoneinfo.py`).

## Interface

- `[pcp-zoneinfo.py:ReportingMetricRepository]` — Python class
- `[pcp-zoneinfo.py:ZoneStatUtil]` — Python class
- `[pcp-zoneinfo.py:ZoneinfoReport]` — Python class
- `[pcp-zoneinfo.py:ZoneinfoOptions]` — Python class
- `[pcp-zoneinfo.py:__init__]` — function/method
- `[pcp-zoneinfo.py:current_value]` — function/method
- `[pcp-zoneinfo.py:names]` — function/method
- `[pcp-zoneinfo.py:metric_value]` — function/method
- `[pcp-zoneinfo.py:protection]` — function/method
- `[pcp-zoneinfo.py:protection_names]` — function/method
- `[pcp-zoneinfo.py:print_report]` — function/method
- `[pcp-zoneinfo.py:report]` — function/method

## Invariants

- `[pcp-zoneinfo.py:pmOptions]` — validates CLI options and metric arguments
- `[pcp-zoneinfo.py:pmErr]` — validates metric/configuration bounds and raises error on invalid state

## Side Effects

- `[pcp-zoneinfo.py:pmContext]` — opens PMAPI context to fetch live or archive metrics

## Verification

- Run: `cd qa && ./check`

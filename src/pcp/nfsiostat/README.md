# nfsiostat

## Overview

`pcp-nfsiostat` subcommand utility reporting `nfsiostat` performance metrics via PMAPI (`pcp-nfsiostat.py`).

## Interface

- `[pcp-nfsiostat.py:ReportingMetricRepository]` — Python class
- `[pcp-nfsiostat.py:NfsioStatUtil]` — Python class
- `[pcp-nfsiostat.py:NfsiostatReport]` — Python class
- `[pcp-nfsiostat.py:NfsiostatOptions]` — Python class
- `[pcp-nfsiostat.py:adjust_length]` — function/method
- `[pcp-nfsiostat.py:__init__]` — function/method
- `[pcp-nfsiostat.py:previous_value]` — function/method
- `[pcp-nfsiostat.py:current_value]` — function/method
- `[pcp-nfsiostat.py:get_timestamp]` — function/method
- `[pcp-nfsiostat.py:print_report]` — function/method
- `[pcp-nfsiostat.py:report]` — function/method

## Invariants

- `[pcp-nfsiostat.py:pmOptions]` — validates CLI options and metric arguments
- `[pcp-nfsiostat.py:ValueError]` — validates metric/configuration bounds and raises error on invalid state

## Side Effects

- None

## Verification

- Run: `cd qa && ./check`

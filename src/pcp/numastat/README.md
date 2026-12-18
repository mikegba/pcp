# numastat

## Overview

`pcp-numastat` subcommand utility reporting `numastat` performance metrics via PMAPI (`pcp-numastat.py`).

## Interface

- `[pcp-numastat.py:MetricRepository]` — Python class
- `[pcp-numastat.py:NUMAStat]` — Python class
- `[pcp-numastat.py:ProcessNUMAStat]` — Python class
- `[pcp-numastat.py:NumaStatOption]` — Python class
- `[pcp-numastat.py:NumaStatReport]` — Python class
- `[pcp-numastat.py:prefix]` — function/method
- `[pcp-numastat.py:__init__]` — function/method
- `[pcp-numastat.py:current_values]` — function/method
- `[pcp-numastat.py:resize]` — function/method
- `[pcp-numastat.py:print_mem]` — function/method
- `[pcp-numastat.py:print_numa]` — function/method
- `[pcp-numastat.py:print_processes]` — function/method
- `[pcp-numastat.py:override]` — function/method

## Invariants

- `[pcp-numastat.py:pmOptions]` — validates CLI options and metric arguments
- `[pcp-numastat.py:ValueError]` — validates metric/configuration bounds and raises error on invalid state

## Side Effects

- None

## Verification

- Run: `cd qa && ./check`

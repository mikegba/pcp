# meminfo

## Overview

`pcp-meminfo` subcommand utility reporting `meminfo` performance metrics via PMAPI (`pcp-meminfo.py`).

## Interface

- `[pcp-meminfo.py:MeminfoReport]` — Python class
- `[pcp-meminfo.py:MeminfoOptions]` — Python class
- `[pcp-meminfo.py:__init__]` — function/method
- `[pcp-meminfo.py:getMetricName]` — function/method
- `[pcp-meminfo.py:report]` — function/method

## Invariants

- `[pcp-meminfo.py:pmOptions]` — validates CLI options and metric arguments
- `[pcp-meminfo.py:pmErr]` — validates metric/configuration bounds and raises error on invalid state

## Side Effects

- None

## Verification

- Run: `cd qa && ./check`

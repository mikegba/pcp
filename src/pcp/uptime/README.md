# uptime

## Overview

`pcp-uptime` subcommand utility reporting `uptime` performance metrics via PMAPI (`pcp-uptime.py`).

## Interface

- `[pcp-uptime.py:Uptime]` — Python class
- `[pcp-uptime.py:print_timestamp]` — function/method
- `[pcp-uptime.py:print_uptime]` — function/method
- `[pcp-uptime.py:print_users]` — function/method
- `[pcp-uptime.py:print_load]` — function/method
- `[pcp-uptime.py:__init__]` — function/method
- `[pcp-uptime.py:execute]` — function/method
- `[pcp-uptime.py:connect]` — function/method

## Invariants

- `[pcp-uptime.py:pmOptions]` — validates CLI options and metric arguments
- `[pcp-uptime.py:PM_ERR_VALUE]` — validates metric/configuration bounds and raises error on invalid state

## Side Effects

- `[pcp-uptime.py:pmContext]` — opens PMAPI context to fetch live or archive metrics

## Verification

- Run: `cd qa && ./check`

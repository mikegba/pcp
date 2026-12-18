# netstat

## Overview

`pcp-netstat` subcommand utility reporting `netstat` performance metrics via PMAPI (`pcp-netstat.py`).

## Interface

- `[pcp-netstat.py:NetstatReport]` — Python class
- `[pcp-netstat.py:NetstatOptions]` — Python class
- `[pcp-netstat.py:__init__]` — function/method
- `[pcp-netstat.py:print_metric]` — function/method
- `[pcp-netstat.py:report]` — function/method
- `[pcp-netstat.py:override]` — function/method
- `[pcp-netstat.py:extraOptions]` — function/method

## Invariants

- `[pcp-netstat.py:pmOptions]` — validates CLI options and metric arguments
- `[pcp-netstat.py:ValueError]` — validates metric/configuration bounds and raises error on invalid state

## Side Effects

- `[pcp-netstat.py:socket]` — performs network / HTTP I/O

## Verification

- Run: `cd qa && ./check`

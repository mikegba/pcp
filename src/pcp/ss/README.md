# ss

## Overview

`pcp-ss` subcommand utility reporting `ss` performance metrics via PMAPI (`pcp-ss.py`).

## Interface

- `[pcp-ss.py:SS]` — Python class
- `[pcp-ss.py:remove_prefix]` — function/method
- `[pcp-ss.py:__init__]` — function/method
- `[pcp-ss.py:options]` — function/method
- `[pcp-ss.py:connect]` — function/method
- `[pcp-ss.py:traverseCB]` — function/method
- `[pcp-ss.py:fetch]` — function/method
- `[pcp-ss.py:strfield]` — function/method
- `[pcp-ss.py:intfield]` — function/method
- `[pcp-ss.py:boolfield]` — function/method
- `[pcp-ss.py:filter_netid]` — function/method
- `[pcp-ss.py:filter_ipv46]` — function/method
- `[pcp-ss.py:filter_listening]` — function/method
- `[pcp-ss.py:report]` — function/method

## Invariants

- `[pcp-ss.py:argparse]` — validates CLI options and metric arguments
- `[pcp-ss.py:PMDA]` — enforces PMDA domain and metric descriptor schema
- `[pcp-ss.py:PM_ERR_EOL]` — validates metric/configuration bounds and raises error on invalid state

## Side Effects

- `[pcp-ss.py:pmfg]` — opens PMAPI context to fetch live or archive metrics
- `[pcp-ss.py:socket]` — performs network / HTTP I/O

## Verification

- Run: `cd qa && ./check`

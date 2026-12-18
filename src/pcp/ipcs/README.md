# ipcs

## Overview

`pcp-ipcs` subcommand utility reporting `ipcs` performance metrics via PMAPI (`pcp-ipcs.py`).

## Interface

- `[pcp-ipcs.py:Ipcs]` — Python class
- `[pcp-ipcs.py:__init__]` — function/method
- `[pcp-ipcs.py:options]` — function/method
- `[pcp-ipcs.py:option]` — function/method
- `[pcp-ipcs.py:extract]` — function/method
- `[pcp-ipcs.py:execute]` — function/method
- `[pcp-ipcs.py:get_pagesize]` — function/method
- `[pcp-ipcs.py:report]` — function/method
- `[pcp-ipcs.py:connect]` — function/method

## Invariants

- `[pcp-ipcs.py:pmOptions]` — validates CLI options and metric arguments
- `[pcp-ipcs.py:Semaphore]` — enforces thread synchronization invariant
- `[pcp-ipcs.py:pmErr]` — validates metric/configuration bounds and raises error on invalid state

## Side Effects

- `[pcp-ipcs.py:pmContext]` — opens PMAPI context to fetch live or archive metrics

## Verification

- Run: `cd qa && ./check`

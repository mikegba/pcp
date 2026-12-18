# free

## Overview

`pcp-free` subcommand utility reporting `free` performance metrics via PMAPI (`pcp-free.py`).

## Interface

- `[pcp-free.py:Free]` — Python class
- `[pcp-free.py:__init__]` — function/method
- `[pcp-free.py:options]` — function/method
- `[pcp-free.py:override]` — function/method
- `[pcp-free.py:option]` — function/method
- `[pcp-free.py:scale]` — function/method
- `[pcp-free.py:extract]` — function/method
- `[pcp-free.py:execute]` — function/method
- `[pcp-free.py:report]` — function/method
- `[pcp-free.py:connect]` — function/method

## Invariants

- `[pcp-free.py:pmOptions]` — validates CLI options and metric arguments
- `[pcp-free.py:pmErr]` — validates metric/configuration bounds and raises error on invalid state

## Side Effects

- `[pcp-free.py:pmContext]` — opens PMAPI context to fetch live or archive metrics

## Verification

- Run: `cd qa && ./check`

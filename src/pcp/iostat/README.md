# iostat

## Overview

`pcp-iostat` subcommand utility reporting `iostat` performance metrics via PMAPI (`pcp-iostat.py`).

## Interface

- `[pcp-iostat.py:IostatReport]` — Python class
- `[pcp-iostat.py:IostatOptions]` — Python class
- `[pcp-iostat.py:aggregate]` — function/method
- `[pcp-iostat.py:timeStampDelta]` — function/method
- `[pcp-iostat.py:instlist]` — function/method
- `[pcp-iostat.py:curVals]` — function/method
- `[pcp-iostat.py:prevVals]` — function/method
- `[pcp-iostat.py:report]` — function/method
- `[pcp-iostat.py:checkOptions]` — function/method
- `[pcp-iostat.py:extraOptions]` — function/method
- `[pcp-iostat.py:__init__]` — function/method

## Invariants

- `[pcp-iostat.py:pmOptions]` — validates CLI options and metric arguments
- `[pcp-iostat.py:KeyError]` — validates metric/configuration bounds and raises error on invalid state

## Side Effects

- None

## Verification

- Run: `cd qa && ./check`

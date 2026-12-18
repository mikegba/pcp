# tapestat

## Overview

`pcp-tapestat` subcommand utility reporting `tapestat` performance metrics via PMAPI (`pcp-tapestat.py`).

## Interface

- `[pcp-tapestat.py:TapestatReport]` — Python class
- `[pcp-tapestat.py:TapestatOptions]` — Python class
- `[pcp-tapestat.py:aggregate]` — function/method
- `[pcp-tapestat.py:timeStampDelta]` — function/method
- `[pcp-tapestat.py:instlist]` — function/method
- `[pcp-tapestat.py:curVals]` — function/method
- `[pcp-tapestat.py:prevVals]` — function/method
- `[pcp-tapestat.py:report]` — function/method
- `[pcp-tapestat.py:checkOptions]` — function/method
- `[pcp-tapestat.py:extraOptions]` — function/method
- `[pcp-tapestat.py:__init__]` — function/method

## Invariants

- `[pcp-tapestat.py:pmOptions]` — validates CLI options and metric arguments
- `[pcp-tapestat.py:KeyError]` — validates metric/configuration bounds and raises error on invalid state

## Side Effects

- None

## Verification

- Run: `cd qa && ./check`

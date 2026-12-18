# rocestat

## Overview

`pcp-rocestat` subcommand utility reporting `rocestat` performance metrics via PMAPI (`pcp-rocestat.py`).

## Interface

- `[pcp-rocestat.py:RoceStatOptions]` — Python class
- `[pcp-rocestat.py:ROCeStatReport]` — Python class
- `[pcp-rocestat.py:extra_options]` — function/method
- `[pcp-rocestat.py:__init__]` — function/method
- `[pcp-rocestat.py:report]` — function/method
- `[pcp-rocestat.py:split_lane]` — function/method
- `[pcp-rocestat.py:convert_to_gbps]` — function/method

## Invariants

- `[pcp-rocestat.py:pmOptions]` — validates CLI options and metric arguments
- `[pcp-rocestat.py:pmErr]` — validates metric/configuration bounds and raises error on invalid state

## Side Effects

- None

## Verification

- Run: `cd qa && ./check`

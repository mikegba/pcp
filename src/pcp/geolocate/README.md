# geolocate

## Overview

`pcp-geolocate` subcommand utility reporting `geolocate` performance metrics via PMAPI (`pcp-geolocate.py`).

## Interface

- `[pcp-geolocate.py:finish]` — function/method
- `[pcp-geolocate.py:ipinfo]` — function/method

## Invariants

- None

## Side Effects

- `[pcp-geolocate.py:pmContext]` — opens PMAPI context to fetch live or archive metrics
- `[pcp-geolocate.py:urllib]` — performs network / HTTP I/O
- `[pcp-geolocate.py:open]` — reads or writes local files

## Verification

- Run: `cd qa && ./check`

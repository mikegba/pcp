# buddyinfo

## Overview

`pcp-buddyinfo` subcommand utility reporting `buddyinfo` performance metrics via PMAPI (`pcp-buddyinfo.py`).

## Interface

- `[pcp-buddyinfo.py:ReportingMetricRepository]` — Python class
- `[pcp-buddyinfo.py:BuddyStatUtil]` — Python class
- `[pcp-buddyinfo.py:BuddyinfoReport]` — Python class
- `[pcp-buddyinfo.py:BuddyinfoOptions]` — Python class
- `[pcp-buddyinfo.py:adjust_length]` — function/method
- `[pcp-buddyinfo.py:__init__]` — function/method
- `[pcp-buddyinfo.py:current_value]` — function/method
- `[pcp-buddyinfo.py:buddy_pages]` — function/method
- `[pcp-buddyinfo.py:buddy_total_pages]` — function/method
- `[pcp-buddyinfo.py:names]` — function/method
- `[pcp-buddyinfo.py:print_report]` — function/method
- `[pcp-buddyinfo.py:report]` — function/method
- `[pcp-buddyinfo.py:extraOptions]` — function/method

## Invariants

- `[pcp-buddyinfo.py:pmOptions]` — validates CLI options and metric arguments
- `[pcp-buddyinfo.py:pmErr]` — validates metric/configuration bounds and raises error on invalid state

## Side Effects

- None

## Verification

- Run: `cd qa && ./check`

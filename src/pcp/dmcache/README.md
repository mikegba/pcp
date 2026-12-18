# dmcache

## Overview

`pcp-dmcache` subcommand utility reporting `dmcache` performance metrics via PMAPI (`pcp-dmcache.py`).

## Interface

- `[pcp-dmcache.py:DmCachePrinter]` — Python class
- `[pcp-dmcache.py:option]` — function/method
- `[pcp-dmcache.py:cache_value]` — function/method
- `[pcp-dmcache.py:cache_percent]` — function/method
- `[pcp-dmcache.py:cache_dict]` — function/method
- `[pcp-dmcache.py:max_lv_length]` — function/method
- `[pcp-dmcache.py:__init__]` — function/method
- `[pcp-dmcache.py:report_values]` — function/method
- `[pcp-dmcache.py:report]` — function/method

## Invariants

- `[pcp-dmcache.py:pmOptions]` — validates CLI options and metric arguments
- `[pcp-dmcache.py:pmErr]` — validates metric/configuration bounds and raises error on invalid state

## Side Effects

- None

## Verification

- Run: `cd qa && ./check`

# slabinfo

## Overview

`pcp-slabinfo` subcommand utility reporting `slabinfo` performance metrics via PMAPI (`pcp-slabinfo.py`).

## Interface

- `[pcp-slabinfo.py:ReportingMetricRepository]` — Python class
- `[pcp-slabinfo.py:SlabStatUtil]` — Python class
- `[pcp-slabinfo.py:SlabinfoReport]` — Python class
- `[pcp-slabinfo.py:SlabinfoOptions]` — Python class
- `[pcp-slabinfo.py:adjust_length]` — function/method
- `[pcp-slabinfo.py:__init__]` — function/method
- `[pcp-slabinfo.py:current_value]` — function/method
- `[pcp-slabinfo.py:active_objs]` — function/method
- `[pcp-slabinfo.py:objs_size]` — function/method
- `[pcp-slabinfo.py:obj_total]` — function/method
- `[pcp-slabinfo.py:slab_total_size]` — function/method
- `[pcp-slabinfo.py:objects_per_slab]` — function/method
- `[pcp-slabinfo.py:page_per_slab]` — function/method
- `[pcp-slabinfo.py:slab_active]` — function/method

## Invariants

- `[pcp-slabinfo.py:pmOptions]` — validates CLI options and metric arguments
- `[pcp-slabinfo.py:pmErr]` — validates metric/configuration bounds and raises error on invalid state

## Side Effects

- None

## Verification

- Run: `cd qa && ./check`

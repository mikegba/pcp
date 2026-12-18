# pcp2influxdb

## Overview

Metric export utility (`pcp2influxdb`) streaming live or archived PCP performance metrics to `influxdb` (`pcp2influxdb.py`).

## Interface

- `[pcp2influxdb.py:Metric]` — Python class
- `[pcp2influxdb.py:WriteBody]` — Python class
- `[pcp2influxdb.py:PCP2InfluxDB]` — Python class
- `[pcp2influxdb.py:__init__]` — function/method
- `[pcp2influxdb.py:add_field]` — function/method
- `[pcp2influxdb.py:set_tag_string]` — function/method
- `[pcp2influxdb.py:sanitize_name]` — function/method
- `[pcp2influxdb.py:set_timestamp]` — function/method
- `[pcp2influxdb.py:add]` — function/method
- `[pcp2influxdb.py:options]` — function/method
- `[pcp2influxdb.py:option_override]` — function/method
- `[pcp2influxdb.py:option]` — function/method
- `[pcp2influxdb.py:connect]` — function/method

## Invariants

- `[pcp2influxdb.py:pmOptions]` — validates CLI options and metric arguments
- `[pcp2influxdb.py:PMDA]` — enforces PMDA domain and metric descriptor schema
- `[pcp2influxdb.py:ValueError]` — validates metric/configuration bounds and raises error on invalid state

## Side Effects

- `[pcp2influxdb.py:pmfg]` — opens PMAPI context to fetch live or archive metrics
- `[pcp2influxdb.py:requests]` — performs network / HTTP I/O

## Verification

- Run: `cd qa && ./check`

# pcp2zabbix

## Overview

Metric export utility (`pcp2zabbix`) streaming live or archived PCP performance metrics to `zabbix` (`pcp2zabbix.py`).

## Interface

- `[pcp2zabbix.py:ZabbixMetric]` — Python class
- `[pcp2zabbix.py:PCP2Zabbix]` — Python class
- `[pcp2zabbix.py:__init__]` — function/method
- `[pcp2zabbix.py:options]` — function/method
- `[pcp2zabbix.py:option_override]` — function/method
- `[pcp2zabbix.py:option]` — function/method
- `[pcp2zabbix.py:connect]` — function/method
- `[pcp2zabbix.py:validate_config]` — function/method
- `[pcp2zabbix.py:execute]` — function/method
- `[pcp2zabbix.py:report]` — function/method
- `[pcp2zabbix.py:write_header]` — function/method
- `[pcp2zabbix.py:recv_from_zabbix]` — function/method
- `[pcp2zabbix.py:send_to_zabbix]` — function/method
- `[pcp2zabbix.py:write_zabbix]` — function/method

## Invariants

- `[pcp2zabbix.py:pmOptions]` — validates CLI options and metric arguments
- `[pcp2zabbix.py:PMDA]` — enforces PMDA domain and metric descriptor schema
- `[pcp2zabbix.py:pmErr]` — validates metric/configuration bounds and raises error on invalid state

## Side Effects

- `[pcp2zabbix.py:pmfg]` — opens PMAPI context to fetch live or archive metrics
- `[pcp2zabbix.py:socket]` — performs network / HTTP I/O

## Verification

- Run: `cd qa && ./check`

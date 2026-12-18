# pcp2xml

## Overview

Metric export utility (`pcp2xml`) streaming live or archived PCP performance metrics to `xml` (`pcp2xml.py`).

## Interface

- `[pcp2xml.py:PCP2XML]` — Python class
- `[pcp2xml.py:__init__]` — function/method
- `[pcp2xml.py:options]` — function/method
- `[pcp2xml.py:option_override]` — function/method
- `[pcp2xml.py:option]` — function/method
- `[pcp2xml.py:connect]` — function/method
- `[pcp2xml.py:validate_config]` — function/method
- `[pcp2xml.py:execute]` — function/method
- `[pcp2xml.py:report]` — function/method
- `[pcp2xml.py:write_header]` — function/method
- `[pcp2xml.py:write_xml]` — function/method
- `[pcp2xml.py:escape_xml_attr]` — function/method
- `[pcp2xml.py:escape_xml_data]` — function/method
- `[pcp2xml.py:get_type_string]` — function/method
- `[pcp2xml.py:create_attrs]` — function/method

## Invariants

- `[pcp2xml.py:pmOptions]` — validates CLI options and metric arguments
- `[pcp2xml.py:PMDA]` — enforces PMDA domain and metric descriptor schema
- `[pcp2xml.py:pmErr]` — validates metric/configuration bounds and raises error on invalid state

## Side Effects

- `[pcp2xml.py:pmfg]` — opens PMAPI context to fetch live or archive metrics
- `[pcp2xml.py:open]` — reads or writes local files

## Verification

- Run: `cd qa && ./check`

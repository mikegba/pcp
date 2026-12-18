# ps

## Overview

`pcp-ps` subcommand utility reporting `ps` performance metrics via PMAPI (`pcp-ps.py`).

## Interface

- `[pcp-ps.py:StdoutPrinter]` — Python class
- `[pcp-ps.py:NoneHandlingPrinterDecorator]` — Python class
- `[pcp-ps.py:ReportingMetricRepository]` — Python class
- `[pcp-ps.py:ProcessFilter]` — Python class
- `[pcp-ps.py:ProcessStatusUtil]` — Python class
- `[pcp-ps.py:ProcessStatus]` — Python class
- `[pcp-ps.py:DynamicProcessReporter]` — Python class
- `[pcp-ps.py:ProcessStatusReporter]` — Python class
- `[pcp-ps.py:ProcessStatReport]` — Python class
- `[pcp-ps.py:ProcessStatOptions]` — Python class
- `[pcp-ps.py:needs_previous_values]` — function/method
- `[pcp-ps.py:Print]` — function/method
- `[pcp-ps.py:__init__]` — function/method

## Invariants

- `[pcp-ps.py:pmOptions]` — validates CLI options and metric arguments
- `[pcp-ps.py:KeyError]` — validates metric/configuration bounds and raises error on invalid state

## Side Effects

- None

## Verification

- Run: `cd qa && ./check`

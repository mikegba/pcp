# pidstat

## Overview

`pcp-pidstat` subcommand utility reporting `pidstat` performance metrics via PMAPI (`pcp-pidstat.py`).

## Interface

- `[pcp-pidstat.py:StdoutPrinter]` — Python class
- `[pcp-pidstat.py:ReportingMetricRepository]` — Python class
- `[pcp-pidstat.py:ProcessCpuUsage]` — Python class
- `[pcp-pidstat.py:CpuUsage]` — Python class
- `[pcp-pidstat.py:ProcessPriority]` — Python class
- `[pcp-pidstat.py:CpuProcessPriorities]` — Python class
- `[pcp-pidstat.py:ProcessMemoryUtil]` — Python class
- `[pcp-pidstat.py:CpuProcessMemoryUtil]` — Python class
- `[pcp-pidstat.py:ProcessStackUtil]` — Python class
- `[pcp-pidstat.py:CpuProcessStackUtil]` — Python class
- `[pcp-pidstat.py:ProcessState]` — Python class
- `[pcp-pidstat.py:CpuProcessState]` — Python class
- `[pcp-pidstat.py:Print]` — function/method
- `[pcp-pidstat.py:__init__]` — function/method
- `[pcp-pidstat.py:current_value]` — function/method

## Invariants

- `[pcp-pidstat.py:pmOptions]` — validates CLI options and metric arguments
- `[pcp-pidstat.py:ValueError]` — validates metric/configuration bounds and raises error on invalid state

## Side Effects

- None

## Verification

- Run: `cd qa && ./check`

# mpstat

## Overview

`pcp-mpstat` subcommand utility reporting `mpstat` performance metrics via PMAPI (`pcp-mpstat.py`).

## Interface

- `[pcp-mpstat.py:StdoutPrinter]` — Python class
- `[pcp-mpstat.py:NamedInterrupts]` — Python class
- `[pcp-mpstat.py:MetricRepository]` — Python class
- `[pcp-mpstat.py:CoreCpuUtil]` — Python class
- `[pcp-mpstat.py:CpuUtil]` — Python class
- `[pcp-mpstat.py:TotalCpuInterrupt]` — Python class
- `[pcp-mpstat.py:TotalInterruptUsage]` — Python class
- `[pcp-mpstat.py:InterruptComputationContext]` — Python class
- `[pcp-mpstat.py:InterruptUsage]` — Python class
- `[pcp-mpstat.py:CpuInterrupts]` — Python class
- `[pcp-mpstat.py:InterruptInstanceMapper]` — Python class
- `[pcp-mpstat.py:HardInterruptUsage]` — Python class
- `[pcp-mpstat.py:Print]` — function/method
- `[pcp-mpstat.py:__init__]` — function/method
- `[pcp-mpstat.py:append_callback]` — function/method

## Invariants

- `[pcp-mpstat.py:pmOptions]` — validates CLI options and metric arguments
- `[pcp-mpstat.py:pmErr]` — validates metric/configuration bounds and raises error on invalid state

## Side Effects

- None

## Verification

- Run: `cd qa && ./check`

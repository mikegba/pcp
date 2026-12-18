# pmrep

## Overview

Performance Co-Pilot daemon/client component (`pmrep`) implemented in `pmrep.py`.

## Interface

- `[pmrep.py:PMReporter]` — Python class
- `[pmrep.py:__init__]` — function/method
- `[pmrep.py:options]` — function/method
- `[pmrep.py:option_override]` — function/method
- `[pmrep.py:option]` — function/method
- `[pmrep.py:connect]` — function/method
- `[pmrep.py:validate_config]` — function/method
- `[pmrep.py:execute]` — function/method
- `[pmrep.py:report]` — function/method
- `[pmrep.py:prepare_writer]` — function/method
- `[pmrep.py:prepare_stdout]` — function/method
- `[pmrep.py:prepare_stdout_std]` — function/method
- `[pmrep.py:prepare_line]` — function/method
- `[pmrep.py:prepare_stdout_colxrow]` — function/method
- `[pmrep.py:set_auto_repeat_header]` — function/method

## Invariants

- `[pmrep.py:pmOptions]` — validates CLI options and metric arguments
- `[pmrep.py:PMDA]` — enforces PMDA domain and metric descriptor schema
- `[pmrep.py:ValueError]` — validates metric/configuration bounds and raises error on invalid state

## Side Effects

- `[pmrep.py:pmfg]` — opens PMAPI context to fetch live or archive metrics
- `[pmrep.py:shutil]` — reads or writes local files

## Verification

- Run: `cd qa && ./check`

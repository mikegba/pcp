# dstat

## Overview

`pcp-dstat` subcommand utility reporting `dstat` performance metrics via PMAPI (`pcp-dstat.py`).

## Interface

- `[pcp-dstat.py:DstatTerminal]` — Python class
- `[pcp-dstat.py:DstatPlugin]` — Python class
- `[pcp-dstat.py:DstatTimePlugin]` — Python class
- `[pcp-dstat.py:DstatTool]` — Python class
- `[pcp-dstat.py:py3round]` — function/method
- `[pcp-dstat.py:__init__]` — function/method
- `[pcp-dstat.py:get_size]` — function/method
- `[pcp-dstat.py:get_color]` — function/method
- `[pcp-dstat.py:set_title]` — function/method
- `[pcp-dstat.py:set_theme]` — function/method
- `[pcp-dstat.py:apply]` — function/method
- `[pcp-dstat.py:prepare_grouptype]` — function/method
- `[pcp-dstat.py:statwidth]` — function/method
- `[pcp-dstat.py:instlist]` — function/method

## Invariants

- `[pcp-dstat.py:pmOptions]` — validates CLI options and metric arguments
- `[pcp-dstat.py:PM_ERR_EOL]` — validates metric/configuration bounds and raises error on invalid state

## Side Effects

- `[pcp-dstat.py:pmfg]` — opens PMAPI context to fetch live or archive metrics
- `[pcp-dstat.py:requests]` — performs network / HTTP I/O
- `[pcp-dstat.py:shutil]` — reads or writes local files

## Verification

- Run: `cd qa && ./check`

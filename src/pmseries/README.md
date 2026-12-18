# pmseries

## Overview

Performance Co-Pilot daemon/client component (`pmseries`) implemented in `pmseries.c, pmseries_import.py`.

## Interface

- `[pmseries.c:series_flags]` — typedef structure/enum
- `[pmseries.c:series_entry]` — typedef structure/enum
- `[pmseries.c:series_command]` — typedef structure/enum
- `[pmseries.c:series_label]` — typedef structure/enum
- `[pmseries.c:series_inst]` — typedef structure/enum
- `[pmseries.c:series_data]` — typedef structure/enum
- `[pmseries.c:heuristic_archive_query]` — public function
- `[pmseries.c:heuristic_time_query]` — public function
- `[pmseries.c:main]` — CLI entry point
- `[pmseries.c:longopts]` — `pmLongOptions` descriptor table
- `[pmseries.c:opts]` — `pmOptions` descriptor table
- `[pmseries_import.py:base_archive_path]` — function/method
- `[pmseries_import.py:archive_unchanged]` — function/method
- `[pmseries_import.py:format_time]` — function/method
- `[pmseries_import.py:update_time_window]` — function/method
- `[pmseries_import.py:setup_time_window]` — function/method
- `[pmseries_import.py:import_archive]` — function/method
- `[pmseries_import.py:poll]` — function/method
- `[pmseries_import.py:main]` — function/method

## Invariants

- `[pmseries.c:pmGetOptions]` — CLI option validation invariant
- `[pmseries_import.py:argparse]` — validates CLI options and metric arguments
- `[pmseries_import.py:KeyError]` — validates metric/configuration bounds and raises error on invalid state

## Side Effects

- `[pmseries.c:connect]` — performs network / IPC socket I/O
- `[pmseries_import.py:pmContext]` — opens PMAPI context to fetch live or archive metrics
- `[pmseries_import.py:subprocess]` — spawns external commands
- `[pmseries_import.py:open]` — reads or writes local files

## Verification

- Run: `cd qa && ./check`

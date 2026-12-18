# db2local

## Overview

Performance Metrics Domain Agent (PMDA) for `db2local`, collecting and exporting `db2local` subsystem metrics to `pmcd` (`check-config.py`).

## Interface

- `[check-config.py:accessible]` — function/method
- `[check-config.py:expand]` — function/method
- `[check-config.py:resolve]` — function/method
- `[check-config.py:check]` — function/method
- `[check-config.py:main]` — function/method

## Invariants

- `[check-config.py:KeyError]` — validates metric/configuration bounds and raises error on invalid state

## Side Effects

- `[check-config.py:open]` — reads or writes local files

## Verification

- Run: `cd qa && ./check`

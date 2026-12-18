# vllmbench2pcp

## Overview

Archive importer utility (`vllmbench2pcp`) converting `vllmbench` performance data into PCP archive logs (`vllmbench2pcp.py`).

## Interface

- `[vllmbench2pcp.py:register_metrics]` — function/method
- `[vllmbench2pcp.py:add_metric]` — function/method
- `[vllmbench2pcp.py:put_metric_values]` — function/method
- `[vllmbench2pcp.py:timestamp]` — function/method

## Invariants

- `[vllmbench2pcp.py:argparse]` — validates CLI options and metric arguments
- `[vllmbench2pcp.py:KeyError]` — validates metric/configuration bounds and raises error on invalid state

## Side Effects

- `[vllmbench2pcp.py:requests]` — performs network / HTTP I/O
- `[vllmbench2pcp.py:open]` — reads or writes local files

## Verification

- Run: `cd qa && ./check`

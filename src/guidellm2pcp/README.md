# guidellm2pcp

## Overview

Archive importer utility (`guidellm2pcp`) converting `guidellm` performance data into PCP archive logs (`guidellm2pcp.py, reduce.sh`).

## Interface

- `[guidellm2pcp.py:register_metrics]` — function/method
- `[guidellm2pcp.py:add_metric]` — function/method
- `[guidellm2pcp.py:put_metric_values]` — function/method
- `[guidellm2pcp.py:timestamp]` — function/method
- `[guidellm2pcp.py:getinstid]` — function/method

## Invariants

- `[guidellm2pcp.py:argparse]` — validates CLI options and metric arguments
- `[guidellm2pcp.py:KeyError]` — validates metric/configuration bounds and raises error on invalid state

## Side Effects

- `[guidellm2pcp.py:requests]` — performs network / HTTP I/O
- `[guidellm2pcp.py:open]` — reads or writes local files

## Verification

- Run: `cd qa && ./check`

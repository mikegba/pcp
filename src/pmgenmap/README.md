# pmgenmap

## Overview

Performance Co-Pilot daemon/client component (`pmgenmap`) implemented in `pmgenmap.sh`.

## Interface

- `[pmgenmap.sh:pmgenmap]` — module script / definition

## Invariants

- `[pmgenmap.sh:PCP_DIR]` — requires PCP environment configuration (`pcp.env`) to be sourced

## Side Effects

- None

## Verification

- Run: `cd qa && ./check`

# bashrc

## Overview

Programmable Bash tab-completion definitions (`pcp_completion.sh`) for PCP command-line utilities and metric names.

## Interface

- `[pcp_completion.sh:_pcp_complete]` — shell function

## Invariants

- None

## Side Effects

- `[pcp_completion.sh:pmie]` — invokes PCP daemon or utility binaries

## Verification

- Run: `cd qa && ./check`

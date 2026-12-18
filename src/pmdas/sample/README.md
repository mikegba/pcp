# sample

## Overview

Performance Metrics Domain Agent (PMDA) for `sample`, collecting and exporting `sample` subsystem metrics to `pmcd` (`domain.h`).

## Interface

- `[domain.h:SAMPLE]` — macro / constant definition
- `src`: [`./src/README.md`](./src/README.md) - Submodule `src` for the `sample` PMDA (`events.h, percontext.h, proc.h, events.c`).

## Invariants

- None

## Side Effects

- None

## Verification

- Run: `cd qa && ./check`

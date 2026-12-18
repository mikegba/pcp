# pmtrace

## Overview

Performance Co-Pilot daemon/client component (`pmtrace`) implemented in `pmtrace.c`.

## Interface

- `[pmtrace.c:trace_t]` — typedef structure/enum
- `[pmtrace.c:main]` — CLI entry point

## Invariants

- `[pmtrace.c:getopt]` — CLI option validation invariant

## Side Effects

- `[pmtrace.c:execute]` — spawns external child processes

## Verification

- Run: `cd qa && ./check`

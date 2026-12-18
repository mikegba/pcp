# find-filter

## Overview

File timestamp and predicate filter utility (`find-filter`) reading file paths from standard input and filtering by modification or creation time for PCP archive maintenance scripts (`find-filter.c`).

## Interface

- `[find-filter.c:main]` — CLI entry point

## Invariants

- `[find-filter.c:getopt]` — CLI option validation invariant

## Side Effects

- None

## Verification

- Run: `cd qa && ./check`

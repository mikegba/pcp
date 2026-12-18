# hacks

## Overview

PCP component `src/hacks`: Produce metadata stats summary for delta-indom proposal and V3 archives (`delta-indom-stats.c, pmresult-fiddle.c`).

## Interface

- `[delta-indom-stats.c:sortrec_t]` — typedef structure/enum
- `[delta-indom-stats.c:stats_t]` — typedef structure/enum
- `[delta-indom-stats.c:__pmLabel_v2]` — typedef structure/enum
- `[delta-indom-stats.c:main]` — CLI entry point
- `[pmresult-fiddle.c:main]` — CLI entry point

## Invariants

- `[delta-indom-stats.c:PM_UNLOCK]` — thread-safety synchronization invariant
- `[delta-indom-stats.c:getopt]` — CLI option validation invariant
- `[delta-indom-stats.c:PM_ERR_LOGREC]` — PCP error boundary check
- `[pmresult-fiddle.c:assert]` — runtime assertion invariant

## Side Effects

- `[delta-indom-stats.c:pmNewContext]` — queries or mutates PCP metric context over PMAPI

## Verification

- Run: `cd qa && ./check`

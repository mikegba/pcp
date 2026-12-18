# runaspcp

## Overview

Privilege-dropping wrapper utility (`runaspcp`) that switches effective user and group identity to the unprivileged `pcp` account before executing a target command (`runaspcp.c`).

## Interface

- `[runaspcp.c:main]` — CLI entry point
- `[runaspcp.c:longopts]` — `pmLongOptions` descriptor table
- `[runaspcp.c:opts]` — `pmOptions` descriptor table

## Invariants

- `[runaspcp.c:pmGetOptions]` — CLI option validation invariant
- `[runaspcp.c:setuid]` — process privilege / identity invariant

## Side Effects

- `[runaspcp.c:execv]` — spawns external child processes

## Verification

- Run: `cd qa && ./check`

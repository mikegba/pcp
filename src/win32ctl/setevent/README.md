# setevent

## Overview

Windows utility (`pcp-setevent`) for signaling named Win32 events to control PCP daemons (`pcp-setevent.c`).

## Interface

- `[pcp-setevent.c:atosig]` — public function
- `[pcp-setevent.c:main]` — CLI entry point

## Invariants

- None

## Side Effects

- None

## Verification

- Run: `cd qa && ./check`

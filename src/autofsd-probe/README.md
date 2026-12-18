# autofsd-probe

## Overview

RPC health probe utility (`autofsd-probe`) that checks whether a local or remote `autofsd` daemon is responding via SunRPC NULL procedure calls (`autofsd-probe.c`).

## Interface

- `[autofsd-probe.c:main]` — CLI entry point

## Invariants

- `[autofsd-probe.c:getopt]` — CLI option validation invariant

## Side Effects

- `[autofsd-probe.c:write]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

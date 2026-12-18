# pmproxy

## Overview

Intermediate blueprint grouping `src/pmproxy` subdirectories (src) within Performance Co-Pilot.

## Subdirectories & Boundaries

- `src`: [`./src/README.md`](./src/README.md) - Core implementation of the `pmproxy` daemon providing RESTful `pmwebapi`, Redis/Valkey time-series querying, OpenMetrics, OpenTelemetry, and native PCP protocol proxying (`pmproxy.c, server.c, webapi.c, series.c`).

## Interface

- From `./src/`: `[http.h:json_flags_t]` — typedef structure/enum
- From `./src/`: `[http.h:http_flags_t]` — typedef structure/enum
- From `./src/`: `[http.h:http_options_t]` — typedef structure/enum

## Invariants

- From `./src/`: `[deprecated.c:PM_ERR_IPC]` — PCP error boundary check
- From `./src/`: `[http.c:assert]` — runtime assertion invariant

## Side Effects

- From `./src/`: `[server.h:socket]` — performs network / IPC socket I/O
- From `./src/`: `[server.h:write]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

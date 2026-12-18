# src

## Overview

Core implementation of the `pmproxy` daemon providing RESTful `pmwebapi`, Redis/Valkey time-series querying, OpenMetrics, OpenTelemetry, and native PCP protocol proxying (`pmproxy.c, server.c, webapi.c, series.c`).

## Interface

- `[http.h:json_flags_t]` — typedef structure/enum
- `[http.h:http_flags_t]` — typedef structure/enum
- `[http.h:http_options_t]` — typedef structure/enum
- `[http.h:servlet_t]` — typedef structure/enum
- `[http.h:HTTP_COMMON_OPTIONS]` — macro / constant definition
- `[http.h:HTTP_OPTIONS_GET]` — macro / constant definition
- `[http.h:HTTP_OPTIONS_PUT]` — macro / constant definition
- `[http.h:HTTP_OPTIONS_POST]` — macro / constant definition
- `[http.h:HTTP_SERVER_OPTIONS]` — macro / constant definition
- `[http.h:json_push_suffix]` — public declaration
- `[http.h:json_pop_suffix]` — public declaration
- `[http.h:json_string]` — public declaration
- `[http.h:http_transfer]` — public declaration
- `[http.h:http_reply]` — public declaration
- `[http.h:http_error]` — public declaration
- `[openmetrics.h:open_metrics_name]` — public declaration
- `[openmetrics.h:open_metrics_semantics]` — public declaration
- `[openmetrics.h:open_metrics_labels]` — public declaration
- `[opentelemetry.h:open_telemetry_semantics]` — public declaration
- `[opentelemetry.h:open_telemetry_type]` — public declaration

## Invariants

- `[deprecated.c:PM_ERR_IPC]` — PCP error boundary check
- `[http.c:assert]` — runtime assertion invariant
- `[logger.c:PM_ERR_LABEL]` — PCP error boundary check
- `[pmproxy.c:pmgetopt_r]` — CLI option validation invariant
- `[pmproxy.c:getuid]` — process privilege / identity invariant
- `[search.c:assert]` — runtime assertion invariant
- `[series.c:assert]` — runtime assertion invariant
- `[server.c:assert]` — runtime assertion invariant
- `[webapi.c:assert]` — runtime assertion invariant

## Side Effects

- `[server.h:socket]` — performs network / IPC socket I/O
- `[server.h:write]` — performs local filesystem or procfs/sysfs I/O
- `[deprecated.c:socket]` — performs network / IPC socket I/O
- `[deprecated.c:system]` — spawns external child processes
- `[deprecated.c:signal]` — installs process signal handlers
- `[http.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[http.c:mmv_inc_atomvalue]` — maps or mutates shared memory segments
- `[keys.c:connect]` — performs network / IPC socket I/O
- `[logger.c:pmNewContext]` — queries or mutates PCP metric context over PMAPI
- `[logger.c:open]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

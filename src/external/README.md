# external

## Overview

Bundled third-party C library routines used across PCP components, including `fnmatch`, `http_parser`, `jsmn` JSON tokenizer, `lookup2`/`siphash`, `sha1`/`sha256`, `sort_r`, and `uv_callback` (`fnmatch.h, http_parser.h, jsmn.h`).

## Interface

- `[fnmatch.h:FNM_PATHNAME]` — macro / constant definition
- `[fnmatch.h:FNM_NOESCAPE]` — macro / constant definition
- `[fnmatch.h:FNM_PERIOD]` — macro / constant definition
- `[fnmatch.h:FNM_FILE_NAME]` — macro / constant definition
- `[fnmatch.h:FNM_LEADING_DIR]` — macro / constant definition
- `[fnmatch.h:FNM_CASEFOLD]` — macro / constant definition
- `[fnmatch.h:FNM_EXTMATCH]` — macro / constant definition
- `[fnmatch.h:FNM_NOMATCH]` — macro / constant definition
- `[fnmatch.h:FNM_NOSYS]` — macro / constant definition
- `[fnmatch.h:fnmatch]` — public declaration
- `[http_parser.h:http_parser]` — data structure / class definition
- `[http_parser.h:http_parser_settings]` — data structure / class definition
- `[http_parser.h:http_parser_url]` — data structure / class definition
- `[http_parser.h:HTTP_PARSER_VERSION_MAJOR]` — macro / constant definition
- `[http_parser.h:HTTP_PARSER_VERSION_MINOR]` — macro / constant definition
- `[http_parser.h:HTTP_PARSER_VERSION_PATCH]` — macro / constant definition
- `[http_parser.h:HTTP_PARSER_STRICT]` — macro / constant definition
- `[http_parser.h:HTTP_MAX_HEADER_SIZE]` — macro / constant definition
- `[http_parser.h:HTTP_STATUS_MAP]` — macro / constant definition
- `[http_parser.h:HTTP_METHOD_MAP]` — macro / constant definition

## Invariants

- `[http_parser.c:assert]` — runtime assertion invariant

## Side Effects

- `[http_parser.h:socket]` — performs network / IPC socket I/O
- `[http_parser.h:execution]` — spawns external child processes
- `[uv_callback.h:signal]` — installs process signal handlers

## Verification

- Run: `cd qa && ./check`

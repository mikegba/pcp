# verify

## Overview

`pcp-verify` subcommand utility reporting `verify` performance metrics via PMAPI (`pcp-verify.py`).

## Interface

- `[pcp-verify.py:Verifier]` — Python class
- `[pcp-verify.py:BasicReport]` — Python class
- `[pcp-verify.py:SecureReport]` — Python class
- `[pcp-verify.py:ContainersReport]` — Python class
- `[pcp-verify.py:VerifyOptions]` — Python class
- `[pcp-verify.py:setup]` — function/method
- `[pcp-verify.py:current]` — function/method
- `[pcp-verify.py:report]` — function/method
- `[pcp-verify.py:__init__]` — function/method
- `[pcp-verify.py:override]` — function/method
- `[pcp-verify.py:option]` — function/method

## Invariants

- `[pcp-verify.py:pmOptions]` — validates CLI options and metric arguments
- `[pcp-verify.py:PMDA]` — enforces PMDA domain and metric descriptor schema
- `[pcp-verify.py:pmErr]` — validates metric/configuration bounds and raises error on invalid state

## Side Effects

- `[pcp-verify.py:socket]` — performs network / HTTP I/O

## Verification

- Run: `cd qa && ./check`

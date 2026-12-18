# services

## Overview

Windows Service Control Manager wrapper (`pcp-services`) managing `pmcd`, `pmlogger`, `pmie`, and `pmproxy` lifecycle on Windows (`pcp-services.c`).

## Interface

- `[pcp-services.c:PCPSERVICE]` — typedef structure/enum
- `[pcp-services.c:pcpScript]` — public function
- `[pcp-services.c:pcpSetServiceState]` — public function
- `[pcp-services.c:pcpServiceMain]` — public function
- `[pcp-services.c:pcpCollectorsSetup]` — public function
- `[pcp-services.c:pcpInferenceSetup]` — public function
- `[pcp-services.c:pcpProxySetup]` — public function
- `[pcp-services.c:pcpServiceHandler]` — public function
- `[pcp-services.c:pcpCollectorsDispatch]` — public function
- `[pcp-services.c:pcpInferenceDispatch]` — public function
- `[pcp-services.c:pcpProxyDispatch]` — public function
- `[pcp-services.c:main]` — CLI entry point

## Invariants

- None

## Side Effects

- `[pcp-services.c:system]` — spawns external child processes

## Verification

- Run: `cd qa && ./check`

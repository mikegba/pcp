# zabbix-agent

## Overview

Intermediate blueprint grouping `src/zabbix-agent` subdirectories (src) within Performance Co-Pilot.

## Subdirectories & Boundaries

- `src`: [`./src/README.md`](./src/README.md) - Loadable Zabbix agent module (`zbxpcp`) bridging Performance Co-Pilot metrics into Zabbix monitoring via PMAPI (`module.h, zbxpcp.c`).

## Interface

- From `./src/`: `[module.h:ZBX_METRIC]` — typedef structure/enum
- From `./src/`: `[module.h:AGENT_REQUEST]` — typedef structure/enum
- From `./src/`: `[module.h:AGENT_RESULT_V2]` — typedef structure/enum

## Invariants

- From `./src/`: `[zbxpcp.c:PM_ERR_IPC]` — PCP error boundary check

## Side Effects

- From `./src/`: `[zbxpcp.c:pmNewContext]` — queries or mutates PCP metric context over PMAPI

## Verification

- Run: `cd qa && ./check`

# src

## Overview

Loadable Zabbix agent module (`zbxpcp`) bridging Performance Co-Pilot metrics into Zabbix monitoring via PMAPI (`module.h, zbxpcp.c`).

## Interface

- `[module.h:ZBX_METRIC]` — typedef structure/enum
- `[module.h:AGENT_REQUEST]` — typedef structure/enum
- `[module.h:AGENT_RESULT_V2]` — typedef structure/enum
- `[module.h:AGENT_RESULT_V3]` — typedef structure/enum
- `[module.h:ZBX_MODULE_OK]` — macro / constant definition
- `[module.h:ZBX_MODULE_FAIL]` — macro / constant definition
- `[module.h:ZBX_MODULE_API_VERSION_ONE]` — macro / constant definition
- `[module.h:ZBX_MODULE_API_VERSION_TWO]` — macro / constant definition
- `[module.h:CF_HAVEPARAMS]` — macro / constant definition
- `[module.h:CF_MODULE]` — macro / constant definition
- `[module.h:CF_USERPARAMETER]` — macro / constant definition
- `[module.h:AR_UINT64]` — macro / constant definition
- `[zbxpcp.c:zbx_module_init]` — public function
- `[zbxpcp.c:zbx_module_api_version]` — public function
- `[zbxpcp.c:zbx_module_item_list]` — public function
- `[zbxpcp.c:zbx_module_item_timeout]` — public function
- `[zbxpcp.c:zbx_module_uninit]` — public function

## Invariants

- `[zbxpcp.c:PM_ERR_IPC]` — PCP error boundary check

## Side Effects

- `[zbxpcp.c:pmNewContext]` — queries or mutates PCP metric context over PMAPI

## Verification

- Run: `cd qa && ./check`

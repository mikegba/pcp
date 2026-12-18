# python

## Overview

CPython C extension modules (`pmapi.c`, `pmda.c`, `mmv.c`, `pmi.c`, `pmgui.c`) and packaging scripts (`setup.py`) exposing PCP libraries to Python.

## Interface

- `[mmv.c:dict_add]` — module function
- `[pmapi.c:dict_add_unsigned]` — module function
- `[pmapi.c:dict_add]` — module function
- `[pmapi.c:edict_add]` — module function
- `[pmapi.c:timespecToReal]` — module function
- `[pmapi.c:timevalToReal]` — module function
- `[pmapi.c:setIdentity]` — module function
- `[pmapi.c:makeTime]` — module function
- `[pmapi.c:addLongOption]` — module function
- `[pmapi.c:setLongOptionHeader]` — module function
- `[pmapi.c:setLongOptionText]` — module function
- `[pmapi.c:options]` — `pmOptions` descriptor table
- `[pmapi.c:header]` — `pmLongOptions` descriptor table
- `[pmapi.c:text]` — `pmLongOptions` descriptor table
- `[pmapi.c:option]` — `pmLongOptions` descriptor table
- `[pmda.c:pmns_desc]` — public function
- `[pmda.c:pmns_pmid]` — public function
- `[pmda.c:pmns_name]` — public function
- `[pmda.c:pmns_children]` — public function
- `[pmgui.c:pmgui_dict_add]` — module function
- `pcp`: [`./pcp/README.md`](./pcp/README.md) - Pure-Python `pcp` package (`pmapi.py`, `pmda.py`, `mmv.py`, `pmi.py`, `pmgui.py`, `pmcc.py`, `pmconfig.py`) providing ctypes/C-extension wrappers around `libpcp`, `libpcp_pmda`, `libpcp_mmv`, `libpcp_import`, and `libpcp_gui`.

## Invariants

- `[pmapi.c:pmgetopt_r]` — CLI option validation invariant
- `[pmapi.c:PM_ERR_APPVERSION]` — PCP error boundary check
- `[pmda.c:PM_ERR_VALUE]` — PCP error boundary check
- `[pmda.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant

## Side Effects

- `[pmda.c:pmdaDaemon]` — registers PMDA with PMCD and processes metric fetch/instance PDUs
- `[pmda.c:connect]` — performs network / IPC socket I/O
- `[pmda.c:execute]` — spawns external child processes
- `[setup.py:open]` — reads or writes local files

## Verification

- Run: `cd qa && ./check`

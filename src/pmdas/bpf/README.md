# bpf

## Overview

Performance Metrics Domain Agent (PMDA) for `bpf`, collecting and exporting `bpf` subsystem metrics to `pmcd` (`bpf.h, zmalloc.h, bpf.c`).

## Interface

- `[bpf.h:sdsHashCallBack]` — public declaration
- `[bpf.h:sdsCompareCallBack]` — public declaration
- `[bpf.h:sdsDupCallBack]` — public declaration
- `[bpf.h:sdsFreeCallBack]` — public declaration
- `[zmalloc.h:zmalloc]` — public declaration
- `[zmalloc.h:zcalloc]` — public declaration
- `[zmalloc.h:zfree]` — public declaration
- `[bpf.c:bpf_printfn]` — public function
- `[bpf.c:bpf_setrlimit]` — public function
- `[bpf.c:bpf_load_module]` — public function
- `[bpf.c:bpf_load_modules]` — public function
- `[bpf.c:bpf_shutdown]` — public function
- `[bpf.c:bpf_register_module_metrics]` — public function
- `[bpf.c:bpf_fetch]` — public function
- `[bpf.c:bpf_setup_pmns]` — public function
- `[bpf.c:bpf_init]` — public function
- `[bpf.c:main]` — CLI entry point
- `[bpf.c:longopts]` — `pmLongOptions` descriptor table
- `modules`: [`./modules/README.md`](./modules/README.md) - Submodule `modules` for the `bpf` PMDA (`common.h, module.h, netatop.h, bashreadline.c`).

## Invariants

- `[bpf.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant

## Side Effects

- `[bpf.c:pmdaDSO]` — registers PMDA with PMCD and processes metric fetch/instance PDUs

## Verification

- Run: `cd qa && ./check`

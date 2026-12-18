# src

## Overview

Core implementation module (`src/libpcp_import/src`) for `libpcp_import`, providing PCP library routines (`private.h, archive.c, import.c, stuff.c`).

## Interface

- `[private.h:pmi_metric]` — typedef structure/enum
- `[private.h:pmi_indom]` — typedef structure/enum
- `[private.h:pmi_handle]` — typedef structure/enum
- `[private.h:pmi_text]` — typedef structure/enum
- `[private.h:pmi_label]` — typedef structure/enum
- `[private.h:CONTEXT_START]` — macro / constant definition
- `[private.h:CONTEXT_ACTIVE]` — macro / constant definition
- `[private.h:CONTEXT_END]` — macro / constant definition
- `[private.h:CONTEXT_APPEND]` — macro / constant definition
- `[private.h:_PMI_HIDDEN]` — macro / constant definition
- `[archive.c:_pmi_put_result]` — public function
- `[archive.c:_pmi_put_text]` — public function
- `[archive.c:_pmi_put_label]` — public function
- `[archive.c:_pmi_end]` — public function
- `[import.c:pmiDump]` — public function
- `[import.c:pmiUnits]` — public function
- `[import.c:pmiExtraUnits]` — public function
- `[import.c:pmiID]` — public function
- `[import.c:pmiCluster]` — public function
- `[import.c:pmiInDom]` — public function

## Invariants

- `[archive.c:PM_ERR_LOGCHANGETYPE]` — PCP error boundary check
- `[import.c:PM_ERR_LOGCHANGE]` — PCP error boundary check
- `[stuff.c:PM_ERR_CONV]` — PCP error boundary check

## Side Effects

- `[private.h:open]` — performs local filesystem or procfs/sysfs I/O
- `[archive.c:open]` — performs local filesystem or procfs/sysfs I/O
- `[import.c:write]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

# src

## Overview

Core implementation module (`src/libpcp_import1/src`) for `libpcp_import1`, providing PCP library routines (`import.h, private.h, archive.c, import.c`).

## Interface

- `[import.h:PMI_CALL]` — macro / constant definition
- `[import.h:PMI_MAXERRMSGLEN]` — macro / constant definition
- `[import.h:PMI_ERR_BASE]` — macro / constant definition
- `[import.h:PMI_ERR_DUPMETRICNAME]` — macro / constant definition
- `[import.h:PMI_ERR_DUPMETRICID]` — macro / constant definition
- `[import.h:PMI_ERR_DUPINSTNAME]` — macro / constant definition
- `[import.h:PMI_ERR_DUPINSTID]` — macro / constant definition
- `[import.h:PMI_ERR_INSTNOTNULL]` — macro / constant definition
- `[import.h:PMI_ERR_INSTNULL]` — macro / constant definition
- `[import.h:PMI_ERR_BADHANDLE]` — macro / constant definition
- `[import.h:pmiStart]` — public declaration
- `[import.h:pmiUseContext]` — public declaration
- `[import.h:pmiEnd]` — public declaration
- `[private.h:pmi_metric]` — typedef structure/enum
- `[private.h:pmi_indom]` — typedef structure/enum
- `[private.h:pmi_handle]` — typedef structure/enum
- `[private.h:pmi_text]` — typedef structure/enum
- `[private.h:pmi_label]` — typedef structure/enum
- `[private.h:pmi_context]` — typedef structure/enum
- `[private.h:CONTEXT_START]` — macro / constant definition

## Invariants

- `[archive.c:PM_ERR_NOCONTEXT]` — PCP error boundary check
- `[import.c:PM_ERR_NOCONTEXT]` — PCP error boundary check
- `[stuff.c:PM_ERR_CONV]` — PCP error boundary check

## Side Effects

- `[archive.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[import.c:write]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

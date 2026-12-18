# nvidia

## Overview

Performance Metrics Domain Agent (PMDA) for `nvidia`, collecting and exporting `nvidia` subsystem metrics to `pmcd` (`localnvml.h, nvidia.c, localnvml.c`).

## Interface

- `[localnvml.h:nvmlReturn_t]` — typedef structure/enum
- `[localnvml.h:nvmlTemperatureSensors_t]` — typedef structure/enum
- `[localnvml.h:nvmlEnableState_t]` — typedef structure/enum
- `[localnvml.h:nvmlPciInfo_t]` — typedef structure/enum
- `[localnvml.h:nvmlUtilization_t]` — typedef structure/enum
- `[localnvml.h:nvmlMemory_t]` — typedef structure/enum
- `[localnvml.h:nvmlProcessInfo_t]` — typedef structure/enum
- `[localnvml.h:nvmlAccountingStats_t]` — typedef structure/enum
- `[localnvml.h:NVML_DEVICE_NAME_BUFFER_SIZE]` — macro / constant definition
- `[localnvml.h:NVML_DEVICE_UUID_BUFFER_SIZE]` — macro / constant definition
- `[localnvml.h:NVML_DEVICE_PCI_BUS_ID_BUFFER_SIZE]` — macro / constant definition
- `[localnvml.h:NVML_DEVICE_PCI_BUS_ID_BUFFER_V2_SIZE]` — macro / constant definition
- `[localnvml.h:localNvmlInit]` — public declaration
- `[localnvml.h:localNvmlShutdown]` — public declaration
- `[localnvml.h:localNvmlErrStr]` — public declaration
- `[nvidia.c:nvproc_t]` — typedef structure/enum
- `[nvidia.c:nvinfo_t]` — typedef structure/enum
- `[nvidia.c:pcp_nvinfo_t]` — typedef structure/enum
- `[nvidia.c:nvidia_init]` — public function
- `[nvidia.c:main]` — CLI entry point

## Invariants

- `[nvidia.c:PM_ERR_PMID]` — PCP error boundary check
- `[nvidia.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant

## Side Effects

- `[nvidia.c:pmdaDSO]` — registers PMDA with PMCD and processes metric fetch/instance PDUs
- `[localnvml.c:system]` — spawns external child processes

## Verification

- Run: `cd qa && ./check`

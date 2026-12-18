# amdgpu

## Overview

Performance Metrics Domain Agent (PMDA) for `amdgpu`, collecting and exporting `amdgpu` subsystem metrics to `pmcd` (`drm.h, amdgpu.c, drm.c, fake.c`).

## Interface

- `[drm.h:drmReturn_t]` — typedef structure/enum
- `[drm.h:drmMemory_t]` — typedef structure/enum
- `[drm.h:DRMShutdown]` — public declaration
- `[drm.h:DRMErrStr]` — public declaration
- `[drm.h:DRMDeviceGetDevices]` — public declaration
- `[drm.h:getAMDDevice]` — public declaration
- `[drm.h:releaseAMDDevice]` — public declaration
- `[drm.h:DRMDeviceGetName]` — public declaration
- `[drm.h:DRMDeviceGetGPUInfo]` — public declaration
- `[drm.h:DRMDeviceGetMemoryClock]` — public declaration
- `[drm.h:DRMDeviceGetGPUClock]` — public declaration
- `[drm.h:DRMDeviceGetTemperature]` — public declaration
- `[drm.h:DRMDeviceGetGPULoad]` — public declaration
- `[drm.h:DRMDeviceGetGPUAveragePower]` — public declaration
- `[drm.h:DRMDeviceGetMemoryInfo]` — public declaration
- `[amdgpu.c:amdgpu_info_t]` — typedef structure/enum
- `[amdgpu.c:pcp_amdgpuinfo_t]` — typedef structure/enum
- `[amdgpu.c:amdgpu_init]` — public function
- `[amdgpu.c:main]` — CLI entry point
- `[amdgpu.c:indomtab]` — `pmdaIndom` descriptor table

## Invariants

- `[amdgpu.c:PM_ERR_INST]` — PCP error boundary check
- `[amdgpu.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant

## Side Effects

- `[amdgpu.c:pmdaDSO]` — registers PMDA with PMCD and processes metric fetch/instance PDUs
- `[drm.c:open]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

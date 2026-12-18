# src

## Overview

Core implementation module (`src/libpcp_qmc/src`) for `libpcp_qmc`, providing PCP library routines (`qmc.h, qmc_config.h, qmc_context.h, qmc_desc.h`).

## Interface

- `[qmc_context.h:QmcContext]` — data structure / class definition
- `[qmc_desc.h:QmcDesc]` — data structure / class definition
- `[qmc_group.h:QmcGroup]` — data structure / class definition
- `[qmc_indom.h:QmcInstance]` — data structure / class definition
- `[qmc_indom.h:QmcIndom]` — data structure / class definition
- `[qmc_metric.h:QmcEventParameter]` — data structure / class definition
- `[qmc_metric.h:QmcEventRecord]` — data structure / class definition
- `[qmc_metric.h:QmcMetricValue]` — data structure / class definition
- `[qmc_metric.h:QmcMetric]` — data structure / class definition
- `[qmc_source.h:QmcSource]` — data structure / class definition
- `[qmc_time.h:QmcTime]` — data structure / class definition
- `[qmc_time.h:State]` — typedef structure/enum
- `[qmc_time.h:Mode]` — typedef structure/enum
- `[qmc_time.h:Source]` — typedef structure/enum
- `[qmc_time.h:Command]` — typedef structure/enum
- `[qmc_time.h:Packet]` — typedef structure/enum
- `[qmc_time.h:Icon]` — typedef structure/enum
- `[qmc_time.h:DeltaUnits]` — typedef structure/enum
- `[qmc_time.h:DebugOptions]` — typedef structure/enum

## Invariants

- `[qmc_context.cpp:Q_ASSERT]` — runtime assertion invariant
- `[qmc_context.cpp:PM_ERR_IPC]` — PCP error boundary check
- `[qmc_group.cpp:PM_ERR_NOCONTEXT]` — PCP error boundary check
- `[qmc_indom.cpp:Q_ASSERT]` — runtime assertion invariant
- `[qmc_indom.cpp:PM_ERR_INDOM]` — PCP error boundary check
- `[qmc_metric.cpp:Q_ASSERT]` — runtime assertion invariant
- `[qmc_metric.cpp:PM_ERR_VALUE]` — PCP error boundary check
- `[qmc_source.cpp:PM_ERR_NOCONTEXT]` — PCP error boundary check

## Side Effects

- `[qmc_context.cpp:pmLookupName]` — queries or mutates PCP metric context over PMAPI
- `[qmc_group.cpp:pmNewContext]` — queries or mutates PCP metric context over PMAPI
- `[qmc_group.cpp:connect]` — performs network / IPC socket I/O
- `[qmc_metric.cpp:pmLookupName]` — queries or mutates PCP metric context over PMAPI
- `[qmc_source.cpp:pmNewContext]` — queries or mutates PCP metric context over PMAPI

## Verification

- Run: `cd qa && ./check`

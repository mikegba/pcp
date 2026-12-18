# farm

## Overview

Performance Metrics Domain Agent (PMDA) for `farm`, collecting and exporting `farm` subsystem metrics to `pmcd` (`farm_stats.h, pmdafarm.h, farm_stats.c, pmda.c`).

## Interface

- `[farm_stats.h:farm_ata_log_stats]` — data structure / class definition
- `[farm_stats.h:farm_flash_led_events]` — data structure / class definition
- `[farm_stats.h:farm_per_head_stats]` — data structure / class definition
- `[farm_stats.h:farm_scsi_log_stats]` — data structure / class definition
- `[farm_stats.h:farm_scsi_per_head_stats]` — data structure / class definition
- `[farm_stats.h:farm_scsi_per_actuator_stats]` — data structure / class definition
- `[farm_stats.h:farm_scsi_per_actuator_reallocation]` — data structure / class definition
- `[farm_stats.h:MAX_NUMBER_OF_SUPPORTED_HEADS]` — macro / constant definition
- `[farm_stats.h:MAX_NUMBER_OF_LED_EVENTS]` — macro / constant definition
- `[farm_stats.h:MAX_NUMBER_OF_SUPPORTED_SCSI_ACTUATORS]` — macro / constant definition
- `[farm_stats.h:farm_ata_data_fetch]` — public declaration
- `[farm_stats.h:farm_ata_refresh_data]` — public declaration
- `[farm_stats.h:farm_ata_flash_led_events_fetch]` — public declaration
- `[farm_stats.h:farm_ata_refresh_led_events]` — public declaration
- `[farm_stats.h:farm_ata_per_head_stats_fetch]` — public declaration
- `[pmdafarm.h:seagate_disk]` — data structure / class definition
- `[pmdafarm.h:INDOM]` — macro / constant definition
- `[pmdafarm.h:farm_indom]` — public declaration
- `[pmdafarm.h:metrictable_size]` — public declaration
- `[pmdafarm.h:metrictable]` — `pmdaMetric` descriptor table

## Invariants

- `[farm_stats.c:PM_ERR_PMID]` — PCP error boundary check
- `[pmda.c:PM_ERR_INST]` — PCP error boundary check
- `[pmda.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant

## Side Effects

- `[farm_stats.c:popen]` — spawns external child processes
- `[pmda.c:pmdaDSO]` — registers PMDA with PMCD and processes metric fetch/instance PDUs
- `[pmda.c:popen]` — spawns external child processes

## Verification

- Run: `cd qa && ./check`

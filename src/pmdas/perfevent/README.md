# perfevent

## Overview

Performance Metrics Domain Agent (PMDA) for `perfevent`, collecting and exporting `perfevent` subsystem metrics to `pmcd` (`architecture.h, configparser.h, parse_events.h, perfinterface.h`).

## Interface

- `[architecture.h:cpulist_t]` — typedef structure/enum
- `[architecture.h:archinfo_t]` — typedef structure/enum
- `[architecture.h:get_architecture]` — public declaration
- `[architecture.h:free_architecture]` — public declaration
- `[architecture.h:parse_delimited_list]` — public declaration
- `[configparser.h:pmctype_t]` — typedef structure/enum
- `[configparser.h:pmcsetting_t]` — typedef structure/enum
- `[configparser.h:pmcconfiguration_t]` — typedef structure/enum
- `[configparser.h:pmcSettingLists_t]` — typedef structure/enum
- `[configparser.h:pmcderived_t]` — typedef structure/enum
- `[configparser.h:pmcdynamic_t]` — typedef structure/enum
- `[configparser.h:configuration_t]` — typedef structure/enum
- `[configparser.h:CPUCONFIG_EACH_CPU]` — macro / constant definition
- `[configparser.h:CPUCONFIG_EACH_NUMANODE]` — macro / constant definition
- `[configparser.h:CPUCONFIG_ROUNDROBIN_CPU]` — macro / constant definition
- `[configparser.h:CPUCONFIG_ROUNDROBIN_NUMANODE]` — macro / constant definition
- `[configparser.h:parse_configfile]` — public declaration
- `[configparser.h:free_configuration]` — public declaration
- `[parse_events.h:pmu_event]` — data structure / class definition
- `[parse_events.h:property_info]` — data structure / class definition

## Invariants

- `[perfalloc.c:getopt]` — CLI option validation invariant
- `[perfmanager.c:pthread_mutex_lock]` — thread-safety synchronization invariant
- `[pmda.c:PM_ERR_PMID]` — PCP error boundary check
- `[pmda.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant

## Side Effects

- `[architecture.h:write]` — performs local filesystem or procfs/sysfs I/O
- `[architecture.h:system]` — spawns external child processes
- `[configparser.h:write]` — performs local filesystem or procfs/sysfs I/O
- `[parse_events.h:write]` — performs local filesystem or procfs/sysfs I/O
- `[rapl-interface.h:write]` — performs local filesystem or procfs/sysfs I/O
- `[architecture.c:fopen]` — performs local filesystem or procfs/sysfs I/O
- `[architecture.c:system]` — spawns external child processes
- `[parse_events.c:fopen]` — performs local filesystem or procfs/sysfs I/O
- `[parse_events.c:execution]` — spawns external child processes
- `[perfalloc.c:write]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

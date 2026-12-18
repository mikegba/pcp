# linux

## Overview

Performance Metrics Domain Agent (PMDA) for `linux`, collecting and exporting `linux` subsystem metrics to `pmcd` (`convert.h, cpu_topology.h, filesys.h, getinfo.h`).

## Interface

- `[linux.h:CLUSTER_STAT..CLUSTER_CPU_TOPOLOGY]` — Fetch cluster number enumeration (`0` through `98`, bounded by `NUM_CLUSTERS`) mapping kernel `/proc`, `/sys`, and IPC data sources to PMDA metric clusters.
- `[linux.h:REFRESH_NET_MTU..REFRESH_SYSFS_CPU_TOPOLOGY]` — Fine-grained refresh index enumeration starting at `NUM_CLUSTERS` and bounded by `NUM_REFRESHES`.
- `[linux.h:CPU_INDOM..SMT_INDOM]` — Instance domain serial number enumeration (`0` through `47`, bounded by `NUM_INDOMS`).
- `[linux.h:linux_indom]` / `[linux.h:INDOM]` — Returns the `pmInDom` for a given instance domain index.
- `[linux.h:linux_pmda_indom]` / `[linux.h:PMDAINDOM]` — Returns the `pmdaIndom *` entry for a given instance domain index.
- `[linux.h:linux_statsfile]` — Opens a stats file path optionally prefixed by `linux_statspath`.
- `[linux.h:linux_strings_lookup]` / `[linux.h:linux_strings_insert]` — Looks up or inserts deduplicated strings in the `STRINGS_INDOM` `pmdaCache` dictionary.
- `[linux.h:cpuacct_t]`, `[linux.h:cpuinfo_t]`, `[linux.h:cpufreq_t]`, `[linux.h:softnet_t]`, `[linux.h:pernode_t]`, `[linux.h:percpu_t]` — Per-CPU and per-NUMA-node metric data structures.
- `[pmda.c:linux_init]` — Initializes the Linux PMDA (DSO or daemon) using `PMDA_INTERFACE_7`, registers fetch/instance/attribute/label/context callbacks, sets runtime metric descriptor types, and initializes `metrictab` and `indomtab`.
- `[pmda.c:main]` — Daemon entry point that parses `opts` (`-A`, `-D`, `-d`, `-l`, `-U`, `-?`), sets process identity, calls `linux_init`, and runs `pmdaMain`.

## Invariants

- `[linux.h:CLUSTER_IB]`, `[linux.h:CLUSTER_INTERRUPT_LINES]`, `[linux.h:CLUSTER_INTERRUPT_OTHER]`, `[linux.h:CLUSTER_LV]` — Deprecated cluster numbers (`29`, `49`, `50`, `52`) must not be reused.
- `[linux.h:LV_INDOM_DEPRECATED]`, `[linux.h:INTERRUPT_NAMES_INDOM_DEPRECATED]`, `[linux.h:SOFTIRQ_NAMES_INDOM_DEPRECATED]` — Deprecated instance domain numbers (`22`, `26`, `27`) must not be reused.
- `[linux.h:KERNEL_UTYPE]` / `[pmda.c:linux_init]` — Metrics initialized with `KERNEL_UTYPE` (`PM_TYPE_NOSUPPORT`) in `CLUSTER_STAT` must have their descriptor type resolved at runtime (`PM_TYPE_U64` or `PM_TYPE_U32`) based on kernel version; any remaining `PM_TYPE_NOSUPPORT` entry triggers an error diagnostic.

## Side Effects

- `[pmda.c:linux_init]` — Reads environment variables (`LINUX_STATSPATH`, `LINUX_MDADM`, `LINUX_ACCESS`, pagesize override) to set `linux_test_mode`, `linux_statspath`, `linux_mdadm`, `_pm_pageshift`, and `all_access`.
- `[pmda.c:linux_init]` — Calls `uname(&kernel_uname)`, mutates `metrictab` descriptor types in-place, connects to `pmdaroot` via `pmdaRootConnect(NULL)`, and configures `STRINGS_INDOM` via `pmdaCacheOp(INDOM(STRINGS_INDOM), PMDA_CACHE_STRINGS)`.
- `[pmda.c:main]` — Opens `linux.log` via `pmdaOpenLog`, changes process identity via `pmSetProcessIdentity` (default `"root"` or `-U` option), and connects to PMCD.

## Verification

- Run: `cd qa && ./check`

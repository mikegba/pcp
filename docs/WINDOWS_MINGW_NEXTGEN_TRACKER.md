# MinGW-w64 PCP Next-Generation Windows Uplift: Multi-Gated Implementation Plan & Progress Tracker

**Target Repository:** `c:\Users\adm1xrw\Projects\External\pcp` (`https://github.com/mikegba/pcp.git`)  
**Source Research & Reference Codebase:** `c:\Users\adm1xrw\Projects\External\metrics_providers`  
**Build & Test Toolchain:** MSYS2 MinGW-w64 (`x86_64-w64-mingw32-gcc`), Autoconf, `GNUmakefile` (`builddefs` / `buildrules`), WiX Toolset (`build/windows/pcp.wxs`), and PCP `qa/` test suite.

---

## 1. Architectural & Engineering Governance

1. **Strict MinGW-w64 & Upstream PCP Build Compatibility:**
   - All C code must compile cleanly with `x86_64-w64-mingw32-gcc` under `make default_pcp` using standard MinGW-w64 Win32 headers (`<windows.h>`, `<winioctl.h>`, `<evntrace.h>`, `<tdh.h>`, `<pdh.h>`, `<iphlpapi.h>`, `<psapi.h>`, `<powrprof.h>`).
   - Zero MSVC-only pragmas (`#pragma comment(lib, ...)`) or MSVC-only CRT extensions (`strncpy_s` replaced with `pmstrncpy` / bounded `snprintf`; `MemoryBarrier()` mapped to `__sync_synchronize()` on GCC).
   - Vendor GPU libraries (`nvml.dll`, `atiadlxx.dll`) are loaded dynamically at runtime via `LoadLibraryA` / `GetProcAddress` so zero proprietary SDK headers or import libraries are required at compile time.
2. **Canonical PCP Domain Allocation (`src/pmns/stdpmid`):**
   - **Domain `WINDOWS = 79` (`src/pmdas/windows` / `pmda_windows.dll`):** Core NT kernel, memory, process, PSI pressure, plus new clusters for Storage (`FltMgr` mini-filters, S2D, NVMe SMART IOCTLs), Hardware/RAPL/Thermals/GPU, Hyper-V/WSL2/vSwitch/Containers, and Enterprise Workloads (`IIS`, `AD DS`, `MSSQL`).
   - **Domain `ETW = 87` (`src/pmdas/etw` / `pmda_etw.dll` + `pmda_etw.exe`):** Revived and uplifted Event Tracing for Windows PMDA combining Nathan Scott's `etw.kernel.process.*` event queues with lock-free SPSC ring-buffer latency histograms (`etw.disk.*`, `etw.network.*`, `etw.memory.*`, `etw.session.*`).
   - **Domain `SOCKETS = 154` (`src/pmdas/windows_sockets` / `pmda_sockets.dll`):** Per-socket TCP state, PID attribution, and RFC 4898 ESTATS.
3. **Mandatory 4-Step Gate Cadence (Applied at Every Gate):**
   - **Phase A — Kent Beck-Style "Tidy-First" Pass:** Dedicated structural cleanup commit (header pruning, dead-code removal, helper extraction, naming consistency) with **zero functional or behavioral change** before new code is written.
   - **Phase B — Feature Implementation & Dual-Mode HAL Test Harness:** Implement the gate's metrics, help text (`help`), PMNS entries (`pmns.*`), `GNUmakefile` rules, and a deterministic 10,000-fetch stress/unit test (`PCP_WINDOWS_MOCK_HAL=1`).
   - **Phase C — 5-Lens Adversarial Review:** Independent hostile review across:
     1. *Lens 1 — Upstream PCP Maintainer & PMAPI Contract* (`pmID`, `pmInDom`, `pmUnits`, `PM_SEM_*`, `newhelp`, `pmnsmerge`).
     2. *Lens 2 — MinGW-w64 Build & Clean-Clone Reproducibility* (`make default_pcp`, `-Wall` cleanliness, zero MSVCisms).
     3. *Lens 3 — Windows Kernel, Security & Privilege Boundaries* (Unprivileged vs. Admin/System graceful degradation, circuit-breaker timeout isolation).
     4. *Lens 4 — Performance, Memory Safety & Concurrency* (Zero per-fetch heap allocations, lock-free SPSC correctness, `<1ms` p99 fetch latency over 10,000 cycles).
     5. *Lens 5 — Observability Completeness & Documentation* (`-T` help text, derived metrics, `pmie` rules, `README`/`INSTALL.md` parity).
   - **Phase D — Adversarial Remediation & Gate Sign-Off:** Fix every Critical, Major, and Minor finding from Phase C, re-verify the build and test suite, update this tracker, and commit as a new additive commit (`git commit`, never `--amend`).

---

## 2. Master Gate Roadmap

```mermaid
flowchart TD
    G1["Gate 1: Foundation Primitives (Zero-Alloc Indom Registry, Circuit Breaker Guard & Dual-Mode HAL)"]
    G2["Gate 2: Advanced Storage Cluster (FltMgr Mini-Filter Latency, S2D & NVMe SMART IOCTLs)"]
    G3["Gate 3: Revive & Uplift pmda_etw (Domain 87 Lock-Free SPSC Ring Buffer & Latency Histograms)"]
    G4["Gate 4: Physical Hardware, RAPL Power, TjMax Thermals & Dynamic NVML/ADLX GPU Cluster"]
    G5["Gate 5: Hyper-V Root/Guest, VP Wait Time (Steal Time), vSwitch & WSL2/Container Cluster"]
    G6["Gate 6: Enterprise Workloads Cluster (IIS w3wp, Active Directory AD DS & MSSQL)"]
    G7["Gate 7: pmchart Views, Derived Configs, pmie Rules, WiX MSI Packaging & Clean-Clone Verification"]

    G1 --> G2 --> G3 --> G4 --> G5 --> G6 --> G7
```

---

## 3. Detailed Gate Checklists & Progress Tracker

### Gate 1: Foundation Primitives (`indom_registry.h`, `nonblocking_guard.h`, `hal_mock.h`) [PENDING]
* **Target Directory:** `src/pmdas/windows/` & `src/pmdas/windows_sockets/`
* **Objective:** Port the zero-allocation dynamic instance registry (`pcp_dyn_indom_t`), non-blocking circuit breaker (`pcp_service_guard_t`), and Dual-Mode Hardware Abstraction Layer (`hal_mock.c` / `hal_mock.h`) to MinGW-w64 C99.

- [ ] **Task 1.1 (Tidy-First):** Prune duplicate Win32 header includes across `src/pmdas/windows/{pmda.c,native.c,fetch.c,instance.c}`, consolidate shared constants into `hypnotoad.h`, and commit with zero behavioral change.
- [ ] **Task 1.2 (Implementation — `indom_registry.h`):** Port `pcp_dyn_indom_t` to MinGW C99 (replacing `strncpy_s` with `pmstrncpy`) for zero-allocation $O(1)$ dynamic instance registration in `src/pmdas/windows`.
- [ ] **Task 1.3 (Implementation — `nonblocking_guard.h`):** Port `pcp_service_guard_t` circuit breaker and expose `pmda.guard.timeouts` (`WINDOWS:5:20`) and `pmda.guard.responsive` (`WINDOWS:5:21`).
- [ ] **Task 1.4 (Implementation — Dual-Mode HAL `hal_mock.c`):** Port CPUID hypervisor vendor detection (`HAL_HYPERVISOR_*`) and `PCP_WINDOWS_MOCK_HAL=1` deterministic fallback into `src/pmdas/windows/hal.c` (`hinv.hypervisor.vendor`, `pmda.hal_mode`).
- [ ] **Task 1.5 (Test Harness):** Add `src/pmdas/windows/test_foundation.c` verifying 10,000 rapid dynamic indom register/unregister cycles with 0 heap allocations and circuit-breaker trip/reset behavior.
- [ ] **Task 1.6 (Adversarial Multi-Lens Review — Gate 1):** Execute 5-lens adversarial review of Gate 1 code, build rules, and PMNS/help entries.
- [ ] **Task 1.7 (Remediation & Sign-Off — Gate 1):** Remediate all Gate 1 review findings, verify `make -C src/pmdas/windows`, and record additive commit.

---

### Gate 2: Storage, Filter Manager (`FltMgr`) Mini-Filter Latency, S2D & NVMe SMART IOCTLs [PENDING]
* **Target Directory:** `src/pmdas/windows/` (`CLUSTER_STORAGE_WIN = 7`, `MINIFILTER_INDOM`, `S2D_POOL_INDOM`, `NVME_INDOM`)
* **Objective:** Expose file-system mini-filter injected latency (`disk.fltmgr.*`), Storage Spaces Direct tiering/health (`disk.s2d.*`), and direct NVMe SMART IOCTL health metrics (`disk.nvme.*`).

- [ ] **Task 2.1 (Tidy-First):** Refactor disk and filesystem instance refresh helpers in `src/pmdas/windows/native.c` into modular section functions before adding storage sub-clusters.
- [ ] **Task 2.2 (Implementation — `disk.fltmgr.*`):** Implement Filter Manager mini-filter enumeration (`FilterFindFirst`/`FilterFindNext` via runtime `LoadLibraryA("fltlib.dll")` + Dual-Mode HAL fallback) exposing `disk.fltmgr.altitude`, `disk.fltmgr.ops_intercepted`, and `disk.fltmgr.injected_latency_us`.
- [ ] **Task 2.3 (Implementation — `disk.s2d.*`):** Implement Storage Spaces / S2D pool metrics (`disk.s2d.read_cache_hit_pct`, `disk.s2d.write_cache_hit_pct`, `disk.s2d.rebuild_progress`, `disk.s2d.pool_health_state`).
- [ ] **Task 2.4 (Implementation — `disk.nvme.*`):** Implement NVMe SMART log queries via `DeviceIoControl` (`IOCTL_STORAGE_QUERY_PROPERTY`) with unprivileged/VM HAL fallback exposing `disk.nvme.{wear_pct,avail_spare_pct,temp_celsius,controller_busy_min,media_errors,data_units_read,data_units_written}`.
- [ ] **Task 2.5 (PMNS & Help Text):** Update `src/pmdas/windows/pmns.disk` and `src/pmdas/windows/help`, and verify `newhelp` compilation.
- [ ] **Task 2.6 (Adversarial Multi-Lens Review — Gate 2):** Execute 5-lens adversarial review of Gate 2 (`pmUnits` dimensional accuracy, unprivileged handle safety, MinGW `<winioctl.h>` compatibility).
- [ ] **Task 2.7 (Remediation & Sign-Off — Gate 2):** Remediate all Gate 2 review findings, verify 10k-fetch stability, and record additive commit.

---

### Gate 3: Revive & Uplift `src/pmdas/etw` (Official PCP Domain `ETW = 87`) [PENDING]
* **Target Directory:** `src/pmdas/etw/` (Domain 87 `ETW`)
* **Objective:** Enable `src/pmdas/etw/GNUmakefile` on MinGW-w64, fix legacy 2011 link dependencies, integrate the lock-free SPSC ring buffer (`ring_buffer.h`), and add real-time `Kernel-Disk` latency histograms, `Kernel-Network` TCP anomalies, and `Kernel-Memory` per-process hard page-fault attribution.

- [ ] **Task 3.1 (Tidy-First):** Clean up compiler warnings, legacy typedefs, and broken `-lpcp_tdh` link flags in `src/pmdas/etw/{GNUmakefile,pmda.c,event.c,tdhlist.c,tdhconsume.c}` so the existing `pmda_etw.dll` compiles cleanly on MSYS2 MinGW-w64.
- [ ] **Task 3.2 (Implementation — Lock-Free SPSC Ring Buffer):** Port `ring_buffer.h` (`pcp_etw_ring_t`, 4,096 slots, `__sync_synchronize()` barrier) into `src/pmdas/etw/ring_buffer.h`.
- [ ] **Task 3.3 (Implementation — ETW Disk, Network, Memory & Session Clusters):** Add clusters `CLUSTER_ETW_SESSION (1)`, `CLUSTER_ETW_DISK (2)`, `CLUSTER_ETW_NETWORK (3)`, and `CLUSTER_ETW_MEMORY (4)` to `src/pmdas/etw/pmda.c`, preserving existing `CLUSTER_ETW_PROCESS (0)` (`etw.kernel.process.*`):
  - `etw.session.{events_processed,buffers_dropped,buffer_pool_kb}`
  - `etw.disk.{latency.bucket_count,proc.read_bytes,proc.write_bytes,p99_latency_us}`
  - `etw.network.tcp.{segments_sent,retransmits,rtt_us,syn_flood_drops,zero_window_probes}`
  - `etw.memory.{hard_faults_total,proc.hard_faults}`
- [ ] **Task 3.4 (Test Harness):** Add `src/pmdas/etw/test_etw_ring.c` stress-testing 200,000 synthetic ETW events through `pcp_etw_ring_t` and verifying histogram bucket conservation (`sum(buckets) == events_processed`).
- [ ] **Task 3.5 (Adversarial Multi-Lens Review — Gate 3):** Execute 5-lens adversarial review of `src/pmdas/etw` (memory barriers, ring overflow accounting, PMNS backward compatibility, unprivileged fallback).
- [ ] **Task 3.6 (Remediation & Sign-Off — Gate 3):** Remediate all Gate 3 review findings, verify `make -C src/pmdas/etw`, and record additive commit.

---

### Gate 4: Physical Hardware, RAPL Power, $T_{j,\max}$ Thermals & Dynamic GPU Telemetry [PENDING]
* **Target Directory:** `src/pmdas/windows/` (`CLUSTER_HARDWARE = 8`, `HW_SOCKET_INDOM`, `HW_GPU_INDOM`, `HW_FAN_INDOM`, `HW_VOLTAGE_INDOM`)
* **Objective:** Expose per-socket CPU/DRAM RAPL energy & power (`hardware.cpu.*`), per-core temperatures vs. $T_{j,\max}$, dynamic `nvml.dll`/`atiadlxx.dll` GPU metrics (`hardware.gpu.*`), and Super I/O fan/voltage sensors (`hardware.fans.*`, `hardware.voltage.*`).

- [ ] **Task 4.1 (Tidy-First):** Organize `CPU_INDOM` and power/frequency structures in `src/pmdas/windows/native.c` for clean socket/core/GPU hierarchy.
- [ ] **Task 4.2 (Implementation — CPU/DRAM RAPL & Core Thermals):** Add `hardware.cpu.{tjmax_c,pkg_temp_c,pkg_energy_uj,dram_energy_uj,pkg_watts,dram_watts,throttle_flags,core_temp_c,core_freq_mhz}` backed by the Dual-Mode HAL.
- [ ] **Task 4.3 (Implementation — Runtime Dynamic GPU Loader + HAL Fallback):** Load `nvml.dll` (`nvmlInit_v2`, `nvmlDeviceGetUtilizationRates`, `nvmlDeviceGetMemoryInfo`, `nvmlDeviceGetTemperature`) via `LoadLibraryA` / `GetProcAddress` with automatic Dual-Mode HAL fallback (`hardware.gpu.{util_pct,vram_used_mb,vram_total_mb,pcie_rx_kbps,pcie_tx_kbps,clock_mhz,hotspot_c}`).
- [ ] **Task 4.4 (Implementation — Super I/O Fans & Voltages):** Add `hardware.fans.rpm[fan]` and `hardware.voltage.mv[rail]` with monotonic counter and bounds validation.
- [ ] **Task 4.5 (PMNS & Help Text):** Add `pmns.hardware` to `src/pmdas/windows/GNUmakefile` and document all metrics in `src/pmdas/windows/help`.
- [ ] **Task 4.6 (Adversarial Multi-Lens Review — Gate 4):** Execute 5-lens adversarial review of Gate 4 (`PM_SEM_COUNTER` energy wrap-around, `LoadLibraryA` search-path safety `LOAD_LIBRARY_SEARCH_SYSTEM32`, unit typing).
- [ ] **Task 4.7 (Remediation & Sign-Off — Gate 4):** Remediate all Gate 4 review findings and record additive commit.

---

### Gate 5: Hyper-V Root/Guest Partition, VP Wait Time (Steal Time), vSwitch & WSL2/Containers [PENDING]
* **Target Directory:** `src/pmdas/windows/` (`CLUSTER_HYPERV = 9`, `HV_VM_INDOM`, `HV_VSWITCH_INDOM`, `HV_CONTAINER_INDOM`)
* **Objective:** Expose Hyper-V root hypervisor counters, guest VM CPU run vs. wait time (Windows CPU steal time), vSwitch packet/drop/offload queues, and WSL2/HostProcess container resource usage.

- [ ] **Task 5.1 (Tidy-First):** Standardize dynamic instance lookup helpers in `src/pmdas/windows/instance.c` to use `pcp_dyn_indom_t`.
- [ ] **Task 5.2 (Implementation — `hyperv.root.*` & `hyperv.vm.*`):** Add `hyperv.root.{hypercalls,intercepts,slat_faults,logical_procs}` and `hyperv.vm.{cpu.run_ms,cpu.wait_ms,mem.assigned_mb,mem.demand_mb}` using PDH `Hyper-V Hypervisor*` counters with Dual-Mode HAL fallback.
- [ ] **Task 5.3 (Implementation — `hyperv.vswitch.*` & `hyperv.container.*`):** Add `hyperv.vswitch.{rx_bytes,tx_bytes,dropped_pkts,broadcast_pkts,offload_qdepth}` and `hyperv.container.{cpu_time_ms,mem_wset_mb,mem_limit_mb}` (discovering `vmwp.exe`, `vmmemWSL`, and Windows container job objects).
- [ ] **Task 5.4 (PMNS & Help Text):** Add `pmns.hyperv` to `src/pmdas/windows/GNUmakefile` and update `src/pmdas/windows/help`.
- [ ] **Task 5.5 (Adversarial Multi-Lens Review — Gate 5):** Execute 5-lens adversarial review of Gate 5 (dynamic VM/container churn handling, zero memory leaks on VM unregister, unit/semantic accuracy).
- [ ] **Task 5.6 (Remediation & Sign-Off — Gate 5):** Remediate all Gate 5 review findings and record additive commit.

---

### Gate 6: Enterprise Windows Workloads (IIS `w3wp`, Active Directory `AD DS` & Enhanced MSSQL) [PENDING]
* **Target Directory:** `src/pmdas/windows/` (`CLUSTER_WORKLOADS = 10`, `IIS_POOL_INDOM`, `SQL_INST_INDOM`)
* **Objective:** Expose IIS worker pool health (`iis.*`), Active Directory Domain Services (`active_directory.*`), and low-overhead SQL Server buffer/latch/deadlock telemetry (`sqlserver.workload.*`) protected by `pcp_service_guard_t` circuit breakers.

- [ ] **Task 6.1 (Tidy-First):** Audit existing `pmns.sqlserver` in `src/pmdas/windows` and isolate optional service probes behind `pcp_service_guard_t`.
- [ ] **Task 6.2 (Implementation — `iis.*`):** Add `iis.pool.{w3wp_count,http_queue_len,requests_total,requests_4xx,requests_5xx,ssl_handshake_ms,thread_starvation}`.
- [ ] **Task 6.3 (Implementation — `active_directory.*`):** Add `active_directory.{ldap_latency_ms,kerberos_ops,ntlm_ops,pending_auths,max_auth_capacity,ntds_cache_hit_pct,repl_backlog}`.
- [ ] **Task 6.4 (Implementation — `sqlserver.workload.*`):** Add `sqlserver.workload.{buffer_hit_pct,latch_wait_ms,page_splits,full_scans,index_searches,deadlocks}` with circuit-breaker timeout isolation (`PM_ERR_AGAIN` when service is stopped/unresponsive).
- [ ] **Task 6.5 (Adversarial Multi-Lens Review — Gate 6):** Execute 5-lens adversarial review of Gate 6 (circuit-breaker behavior when IIS/AD/SQL are absent, zero startup delay on workstation SKUs).
- [ ] **Task 6.6 (Remediation & Sign-Off — Gate 6):** Remediate all Gate 6 review findings and record additive commit.

---

### Gate 7: `.pmchart` Views, Derived Configs, `pmie` Rules, WiX MSI Packaging & Clean-Clone Verification [PENDING]
* **Target Directories:** `src/pmchart/views/`, `src/pmie/examples/`, `build/windows/pcp.wxs`, `qa/`, `INSTALL.md`, `src/pmdas/windows/README`
* **Objective:** Bundle all 6 `.pmchart` views, 6 derived metric configs, and 4 `pmie` rule packs from `metrics_providers`, wire `pmda_etw.dll` and the new configs into `build/windows/pcp.wxs`, update existing documentation in place, and verify an end-to-end clean-clone build (`make default_pcp` + `make -C build/windows pack_pcp`).

- [ ] **Task 7.1 (Tidy-First):** Align metric names across `views/*.pmchart`, `derived/*.conf`, and `rules/*.pmie` with the canonical PCP Domain 79 (`WINDOWS`) and Domain 87 (`ETW`) PMNS paths.
- [ ] **Task 7.2 (Implementation — Configs, Views & Rules):** Install the 6 Windows `.pmchart` views, derived metric configs (`windows-nextgen-derived.conf`), and `pmie` rule packs (`windows_kernel.pmie`, `windows_memory.pmie`, `windows_storage.pmie`, `windows_network_hyperv.pmie`).
- [ ] **Task 7.3 (Implementation — WiX MSI & `qa/` Stress Suite):** Update `build/windows/pcp.wxs` to package `pmda_etw.dll`, `tdhlist.exe`, and the new views/rules/derived configs; add a unified MinGW C test runner (`src/pmdas/windows/test_nextgen_suite.exe`) executing 10,000 rapid fetch cycles across all new clusters.
- [ ] **Task 7.4 (Documentation Update in Place):** Update `INSTALL.md`, `docs/MINGW_W64_WINDOWS_BUILD_GUIDE.md`, `src/pmdas/windows/README`, and `src/pmdas/etw/README` (per `AGENTS.md` Rule 3).
- [ ] **Task 7.5 (Adversarial Multi-Lens Review — Gate 7):** Execute full-system 5-lens adversarial review across all 7 gates, MSI contents, PMNS tree, and documentation.
- [ ] **Task 7.6 (Remediation, Clean-Clone Verification & Final Sign-Off — Gate 7):** Remediate all Gate 7 review findings, validate `make default_pcp` + `make -C build/windows pack_pcp` in a clean clone (`AGENTS.md` Rule 2), and push additive commits to `origin`.

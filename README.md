<picture>
  <source media="(prefers-color-scheme: dark)" srcset="images/pcpicon-light.png">
  <source media="(prefers-color-scheme: light)" srcset="images/pcpicon.png">
  <img alt="Performance Co-Pilot logo" src="images/pcpicon.png">
</picture>

[![CI](https://github.com/performancecopilot/pcp/workflows/CI/badge.svg)](https://performancecopilot.github.io/qa-reports/reports/latest/)
[![Coverity Scan Build Status](https://scan.coverity.com/projects/15853/badge.svg)](https://scan.coverity.com/projects/15853)
[![Documentation Status](https://readthedocs.org/projects/pcp/badge/?version=latest)](https://pcp.readthedocs.io)
[![CII Best Practices](https://bestpractices.coreinfrastructure.org/projects/1872/badge)](https://bestpractices.coreinfrastructure.org/projects/1872)
[![Code of Conduct](https://img.shields.io/badge/Contributor%20Covenant-2.1-4b.svg)](CODE_OF_CONDUCT.md) 

[![Mailing List](https://img.shields.io/badge/Mailing%20List-pcp-blue.svg)](https://groups.io/g/pcp)
[![Slack Team](https://img.shields.io/badge/Slack-pcp-blue.svg)](https://h7zo83mvt1.execute-api.us-west-2.amazonaws.com/Express/)
[![IRC #pcp](https://img.shields.io/badge/IRC-pcp-blue.svg)](https://web.libera.chat/#pcp)
[![Github Release](https://img.shields.io/github/release/performancecopilot/pcp.svg)](https://github.com/performancecopilot/pcp/releases/latest)
[![GHCR](https://img.shields.io/badge/GHCR-ghcr.io-blue?logo=github)](https://github.com/orgs/performancecopilot/packages/container/package/pcp)

Performance Co-Pilot (PCP) provides a framework and services to support
system-level performance monitoring and management. It presents a unifying
abstraction for all of the performance data in a system, and many tools
for interrogating, retrieving and processing that data.

PCP is a feature-rich, mature, extensible, cross-platform toolkit
supporting both live and retrospective analysis. The distributed PCP
architecture makes it especially useful for those seeking centralized
monitoring of distributed processing.

## Installation

For common Linux distributions with prebuilt Performance Co-Pilot packages
you can follow the [Quick install instructions]
[https://pcp.readthedocs.io/en/latest/HowTos/installation/index.html].
See the [INSTALL](INSTALL.md) file for build, installation and configuration steps.

## Usage

The [Performance Co-Pilot Quick Guides]
[https://pcp.readthedocs.io/en/latest/QG/QuickGuides.html]
provide information on how to perform basic tasks with
Performance Co-Pilot.  Check the [Performance Co-Pilot
documentation][https://pcp.io/documentation.html] for addition
information about
[man pages][https://man7.org/linux/man-pages/dir_by_project.html#PCP]
and [guides][https://pcp.readthedocs.io/en/latest/].

## Development

For more information and details on how to contribute to the PCP project
visit [pcp.io](https://pcp.io/community.html).

<!-- EGM_BLUEPRINT_START -->
# Performance Co-Pilot (PCP) Blueprint

## System Overview

Performance Co-Pilot (PCP) is a cross-platform distributed system performance monitoring, collection, archiving, and analysis framework. The repository is organized into the core source tree (`./src/README.md`) implementing libraries, daemons, PMDAs, and CLI/export tools, alongside platform development utilities (`./dev/README.md`).

## Subdirectories & System Boundaries

- `dev`: [`./dev/README.md`](./dev/README.md) - Development and quick-compile utilities for platform-specific PMDA iteration and local build acceleration.
- `src`: [`./src/README.md`](./src/README.md) - Primary source tree for Performance Co-Pilot (PCP), containing core C/C++ libraries (`libpcp*`), public headers (`include`), collection/logging/inference/web daemons (`pmcd`, `pmlogger`, `pmie`, `pmproxy`), Domain Agents (`pmdas`), CLI analysis/archive utilities (`pcp`, `pm*`), exporters (`pcp2*`), importers (`*2pcp`), and Perl/Python language bindings.

## Interface

- From `./src/`: `[include/pcp/pmapi.h:PMAPI_VERSION_4]` — Public Performance Metrics Application Programming Interface (PMAPI) contract
- From `./src/`: `[include/pcp/pmda.h:PMDA_INTERFACE_LATEST]` — Performance Metrics Domain Agent (PMDA) DSO and daemon ABI contract
- From `./src/`: `[libpcp/src/context.c:pmNewContext]` — Core PMAPI context lifecycle, PDU wire protocol, PMNS resolution, and archive reading
- From `./src/`: `[libpcp_pmda/src/mainloop.c:pmdaMain]` — PMDA PDU dispatch loop, callback registration, and instance domain cache helpers
- From `./src/`: `[libpcp_web/src/webgroup.c:pmWebGroupSetup]` — Asynchronous web API, PMSeries time-series query engine, and Valkey/Redis slot management
- From `./src/`: `[pmcd/src/pmcd.c:main]` — Central Performance Metrics Collection Daemon coordinating client connections and PMDAs
- From `./src/`: `[pmlogger/src/pmlogger.c:main]` — Performance metrics archive logging daemon
- From `./src/`: `[pmie/src/pmie.c:main]` — Rule-based Performance Metrics Inference Engine
- From `./dev/`: `[darwin/GNUmakefile:all]` — Default make target building `domain.h`, `pmdadarwin`, and `pmda_darwin.dylib`

## Global Invariants

- From `./src/`: `[libpcp/src/internal.h:c_lock]` — Lock acquisition hierarchy (`contexts_lock` -> `c_lock` -> `pmns_lock`) must be preserved across PMAPI calls
- From `./src/`: `[include/pcp/pmda.h:pmdaResult]` — PMDA interface versions >= `PMDA_INTERFACE_2` must return `pmdaResult` structures matching negotiated domain version
- From `./src/`: `[pmcd/src/pmcd.c:ParseInitAgents]` — PMDA domain numbers in `pmcd.conf` must be unique per active agent instance
- From `./src/`: `[pmlogger/src/checks.c:chk_one]` — Archive temporal metadata, label sets, and metric descriptors (`pmDesc`) must remain consistent across volume switches
- `[GNUmakefile:CONFIGURE_GENERATED]` — Top-level builds require `./configure` to generate `src/include/builddefs`, `src/include/pcp/platform_defs.h`, and `pcp.lsm` prior to invoking `default_pcp`.

## Invariants

- From `./src/`: `[libpcp/src/internal.h:c_lock]` — Lock acquisition hierarchy (`contexts_lock` -> `c_lock` -> `pmns_lock`) must be preserved across PMAPI calls
- From `./src/`: `[include/pcp/pmda.h:pmdaResult]` — PMDA interface versions >= `PMDA_INTERFACE_2` must return `pmdaResult` structures matching negotiated domain version
- From `./src/`: `[pmcd/src/pmcd.c:ParseInitAgents]` — PMDA domain numbers in `pmcd.conf` must be unique per active agent instance
- From `./src/`: `[pmlogger/src/checks.c:chk_one]` — Archive temporal metadata, label sets, and metric descriptors (`pmDesc`) must remain consistent across volume switches
- `[GNUmakefile:CONFIGURE_GENERATED]` — Top-level builds require `./configure` to generate `src/include/builddefs`, `src/include/pcp/platform_defs.h`, and `pcp.lsm` prior to invoking `default_pcp`.

## Global Side Effects

- From `./src/`: `[pmcd/src/pmcd.c:ClientLoop]` — Listens on TCP/Unix domain sockets (`$PCP_PORT`, default 44321) and spawns/communicates with PMDA child processes or DSOs
- From `./src/`: `[pmlogger/src/pmlogger.c:do_work]` — Writes multi-volume PCP archive files (`.index`, `.meta`, `.0`, ...) under `$PCP_LOG_DIR/pmlogger`
- From `./src/`: `[libpcp_mmv/src/mmv_stats.c:mmv_stats_init]` — Creates and memory-maps shared instrumentation files under `$PCP_TMP_DIR/mmv`
- From `./src/`: `[pmproxy/src/server.c:proxylog]` — Binds HTTP/HTTPS/RESP/PCP proxy sockets (default port 44322) and queries time-series backend servers
- `[GNUmakefile:install_pcp]` — Installs binaries, shared libraries, PMDAs, configuration files, and runtime directories into `$PCP_VAR_DIR`, `$PCP_SYSCONF_DIR`, `$PCP_LOG_DIR`, and `$PCP_BIN_DIR`.

## Side Effects

- From `./src/`: `[pmcd/src/pmcd.c:ClientLoop]` — Listens on TCP/Unix domain sockets (`$PCP_PORT`, default 44321) and spawns/communicates with PMDA child processes or DSOs
- From `./src/`: `[pmlogger/src/pmlogger.c:do_work]` — Writes multi-volume PCP archive files (`.index`, `.meta`, `.0`, ...) under `$PCP_LOG_DIR/pmlogger`
- From `./src/`: `[libpcp_mmv/src/mmv_stats.c:mmv_stats_init]` — Creates and memory-maps shared instrumentation files under `$PCP_TMP_DIR/mmv`
- From `./src/`: `[pmproxy/src/server.c:proxylog]` — Binds HTTP/HTTPS/RESP/PCP proxy sockets (default port 44322) and queries time-series backend servers
- `[GNUmakefile:install_pcp]` — Installs binaries, shared libraries, PMDAs, configuration files, and runtime directories into `$PCP_VAR_DIR`, `$PCP_SYSCONF_DIR`, `$PCP_LOG_DIR`, and `$PCP_BIN_DIR`.

## System Verification

- Run: `cd qa && ./check`

## Verification

- Run: `cd qa && ./check`
<!-- EGM_BLUEPRINT_END -->

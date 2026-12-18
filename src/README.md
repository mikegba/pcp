# src

## Overview

Primary source tree for Performance Co-Pilot (PCP), containing core C/C++ libraries (`libpcp*`), public headers (`include`), collection/logging/inference/web daemons (`pmcd`, `pmlogger`, `pmie`, `pmproxy`), Domain Agents (`pmdas`), CLI analysis/archive utilities (`pcp`, `pm*`), exporters (`pcp2*`), importers (`*2pcp`), and Perl/Python language bindings.

## Subdirectories & Boundaries

- `autofsd-probe`: [`./autofsd-probe/README.md`](./autofsd-probe/README.md) - RPC health probe utility (`autofsd-probe`) that checks whether a local or remote `autofsd` daemon is responding via SunRPC NULL procedure calls (`autofsd-probe.c`).
- `bashrc`: [`./bashrc/README.md`](./bashrc/README.md) - Programmable Bash tab-completion definitions (`pcp_completion.sh`) for PCP command-line utilities and metric names.
- `collectl2pcp`: [`./collectl2pcp/README.md`](./collectl2pcp/README.md) - Archive importer utility (`collectl2pcp`) converting `collectl` performance data into PCP archive logs (`metrics.h, collectl2pcp.c, cpu.c, disk.c`).
- `ctl-tools`: [`./ctl-tools/README.md`](./ctl-tools/README.md) - PCP component `src/ctl-tools`: Control script for managing pmlogger and pmie instances. (`ctl-tools.sh, pmiectl.sh, pmlogctl.sh`).
- `dbpmda`: [`./dbpmda/README.md`](./dbpmda/README.md) - Intermediate blueprint grouping `src/dbpmda` subdirectories (src) within Performance Co-Pilot.
- `discover`: [`./discover/README.md`](./discover/README.md) - Kubernetes pod service-discovery helper script (`pcp-kube-pods.sh`) that queries pod IP addresses for `pmfind` and PCP service discovery.
- `external`: [`./external/README.md`](./external/README.md) - Bundled third-party C library routines used across PCP components, including `fnmatch`, `http_parser`, `jsmn` JSON tokenizer, `lookup2`/`siphash`, `sha1`/`sha256`, `sort_r`, and `uv_callback` (`fnmatch.h, http_parser.h, jsmn.h`).
- `find-filter`: [`./find-filter/README.md`](./find-filter/README.md) - File timestamp and predicate filter utility (`find-filter`) reading file paths from standard input and filtering by modification or creation time for PCP archive maintenance scripts (`find-filter.c`).
- `guidellm2pcp`: [`./guidellm2pcp/README.md`](./guidellm2pcp/README.md) - Archive importer utility (`guidellm2pcp`) converting `guidellm` performance data into PCP archive logs (`guidellm2pcp.py, reduce.sh`).
- `hacks`: [`./hacks/README.md`](./hacks/README.md) - PCP component `src/hacks`: Produce metadata stats summary for delta-indom proposal and V3 archives (`delta-indom-stats.c, pmresult-fiddle.c`).
- `include`: [`./include/README.md`](./include/README.md) - Intermediate blueprint grouping `src/include` subdirectories (pcp) within Performance Co-Pilot.
- `indomcachectl`: [`./indomcachectl/README.md`](./indomcachectl/README.md) - Instance domain cache management utility (`indomcachectl`) for inspecting and managing persisted PMDA instance domain cache files in `$PCP_VAR_DIR/config/pmda` (`indomcachectl.c`).
- `libpcp`: [`./libpcp/README.md`](./libpcp/README.md) - Intermediate blueprint grouping `src/libpcp` subdirectories (src) within Performance Co-Pilot.
- `libpcp3`: [`./libpcp3/README.md`](./libpcp3/README.md) - Intermediate blueprint grouping `src/libpcp3` subdirectories (src) within Performance Co-Pilot.
- `libpcp_archive`: [`./libpcp_archive/README.md`](./libpcp_archive/README.md) - Intermediate blueprint grouping `src/libpcp_archive` subdirectories (src) within Performance Co-Pilot.
- `libpcp_gui`: [`./libpcp_gui/README.md`](./libpcp_gui/README.md) - Intermediate blueprint grouping `src/libpcp_gui` subdirectories (src) within Performance Co-Pilot.
- `libpcp_import`: [`./libpcp_import/README.md`](./libpcp_import/README.md) - Intermediate blueprint grouping `src/libpcp_import` subdirectories (src) within Performance Co-Pilot.
- `libpcp_import1`: [`./libpcp_import1/README.md`](./libpcp_import1/README.md) - Intermediate blueprint grouping `src/libpcp_import1` subdirectories (src) within Performance Co-Pilot.
- `libpcp_mmv`: [`./libpcp_mmv/README.md`](./libpcp_mmv/README.md) - Intermediate blueprint grouping `src/libpcp_mmv` subdirectories (src) within Performance Co-Pilot.
- `libpcp_pmcd`: [`./libpcp_pmcd/README.md`](./libpcp_pmcd/README.md) - Intermediate blueprint grouping `src/libpcp_pmcd` subdirectories (src) within Performance Co-Pilot.
- `libpcp_pmda`: [`./libpcp_pmda/README.md`](./libpcp_pmda/README.md) - Intermediate blueprint grouping `src/libpcp_pmda` subdirectories (src) within Performance Co-Pilot.
- `libpcp_qed`: [`./libpcp_qed/README.md`](./libpcp_qed/README.md) - Intermediate blueprint grouping `src/libpcp_qed` subdirectories (src) within Performance Co-Pilot.
- `libpcp_qmc`: [`./libpcp_qmc/README.md`](./libpcp_qmc/README.md) - Intermediate blueprint grouping `src/libpcp_qmc` subdirectories (src) within Performance Co-Pilot.
- `libpcp_qwt`: [`./libpcp_qwt/README.md`](./libpcp_qwt/README.md) - Intermediate blueprint grouping `src/libpcp_qwt` subdirectories (src) within Performance Co-Pilot.
- `libpcp_trace`: [`./libpcp_trace/README.md`](./libpcp_trace/README.md) - Intermediate blueprint grouping `src/libpcp_trace` subdirectories (src) within Performance Co-Pilot.
- `libpcp_web`: [`./libpcp_web/README.md`](./libpcp_web/README.md) - Intermediate blueprint grouping `src/libpcp_web` subdirectories (src) within Performance Co-Pilot.
- `newhelp`: [`./newhelp/README.md`](./newhelp/README.md) - Performance metrics help text compiler (`newhelp`) and validator (`chkhelp`), building indexed help tables and optional SQLite full-text search databases (`search_sqlite.h, newhelp.c, chkhelp.c`).
- `pcp`: [`./pcp/README.md`](./pcp/README.md) - Top-level `pcp(1)` command-line dispatcher (`pcp.sh`) and subcommand suite (`pcp-*`) for system performance summary and monitoring tools.
- `pcp2arrow`: [`./pcp2arrow/README.md`](./pcp2arrow/README.md) - Metric export utility (`pcp2arrow`) streaming live or archived PCP performance metrics to `arrow` (`pcp2arrow.py`).
- `pcp2elasticsearch`: [`./pcp2elasticsearch/README.md`](./pcp2elasticsearch/README.md) - Metric export utility (`pcp2elasticsearch`) streaming live or archived PCP performance metrics to `elasticsearch` (`pcp2elasticsearch.py`).
- `pcp2graphite`: [`./pcp2graphite/README.md`](./pcp2graphite/README.md) - Metric export utility (`pcp2graphite`) streaming live or archived PCP performance metrics to `graphite` (`pcp2graphite.py`).
- `pcp2influxdb`: [`./pcp2influxdb/README.md`](./pcp2influxdb/README.md) - Metric export utility (`pcp2influxdb`) streaming live or archived PCP performance metrics to `influxdb` (`pcp2influxdb.py`).
- `pcp2json`: [`./pcp2json/README.md`](./pcp2json/README.md) - PCP-to-JSON performance metrics exporter tool (`pcp2json`) built on `pcp.pmapi` and `pcp.pmconfig`, formatting live or archived metric samples into structured JSON or extended JSON-B payloads written to stdout, local files, or remote HTTP POST endpoints (`pcp2json.py`).
- `pcp2openmetrics`: [`./pcp2openmetrics/README.md`](./pcp2openmetrics/README.md) - Metric export utility (`pcp2openmetrics`) streaming live or archived PCP performance metrics to `openmetrics` (`pcp2openmetrics.py`).
- `pcp2opentelemetry`: [`./pcp2opentelemetry/README.md`](./pcp2opentelemetry/README.md) - Metric export utility (`pcp2opentelemetry`) streaming live or archived PCP performance metrics to `opentelemetry` (`pcp2opentelemetry.py`).
- `pcp2spark`: [`./pcp2spark/README.md`](./pcp2spark/README.md) - Metric export utility (`pcp2spark`) streaming live or archived PCP performance metrics to `spark` (`pcp2spark.py, PCP2SparkStreamCollector.py`).
- `pcp2template`: [`./pcp2template/README.md`](./pcp2template/README.md) - Metric export utility (`pcp2template`) streaming live or archived PCP performance metrics to `template` (`pcp2template.py`).
- `pcp2xlsx`: [`./pcp2xlsx/README.md`](./pcp2xlsx/README.md) - Metric export utility (`pcp2xlsx`) streaming live or archived PCP performance metrics to `xlsx` (`pcp2xlsx.py`).
- `pcp2xml`: [`./pcp2xml/README.md`](./pcp2xml/README.md) - Metric export utility (`pcp2xml`) streaming live or archived PCP performance metrics to `xml` (`pcp2xml.py`).
- `pcp2zabbix`: [`./pcp2zabbix/README.md`](./pcp2zabbix/README.md) - Metric export utility (`pcp2zabbix`) streaming live or archived PCP performance metrics to `zabbix` (`pcp2zabbix.py`).
- `perl`: [`./perl/README.md`](./perl/README.md) - Intermediate blueprint grouping `src/perl` subdirectories (PMDA) within Performance Co-Pilot.
- `pmcd`: [`./pmcd/README.md`](./pmcd/README.md) - Performance Metrics Collection Daemon (`pmcd`) top-level directory containing shared PMDA installation/removal procedures (`pmdaproc.sh`), service lifecycle scripts (`rc-proc.sh`), and the core daemon implementation in `./src/`.
- `pmcd_wait`: [`./pmcd_wait/README.md`](./pmcd_wait/README.md) - Performance Co-Pilot daemon/client component (`pmcd_wait`) implemented in `pmcd_wait.c`.
- `pmchart`: [`./pmchart/README.md`](./pmchart/README.md) - Performance Co-Pilot daemon/client component (`pmchart`) implemented in `aboutdialog.h, chart.h, chartdialog.h, colorbutton.h`.
- `pmcheck`: [`./pmcheck/README.md`](./pmcheck/README.md) - Performance Co-Pilot daemon/client component (`pmcheck`) implemented in `pmcheck.sh, checkproc.sh`.
- `pmclient`: [`./pmclient/README.md`](./pmclient/README.md) - Performance Co-Pilot daemon/client component (`pmclient`) implemented in `pmclient.c, pmclient_fg.c`.
- `pmconfig`: [`./pmconfig/README.md`](./pmconfig/README.md) - Performance Co-Pilot daemon/client component (`pmconfig`) implemented in `pmconfig.c`.
- `pmcpp`: [`./pmcpp/README.md`](./pmcpp/README.md) - Performance Co-Pilot daemon/client component (`pmcpp`) implemented in `pmcpp.c`.
- `pmdas`: [`./pmdas/README.md`](./pmdas/README.md) - Intermediate blueprint grouping `src/pmdas` subdirectories (aix, amdgpu, apache, bash, bpf, bpftrace, btrfs, cifs, and 55 more) within Performance Co-Pilot.
- `pmdate`: [`./pmdate/README.md`](./pmdate/README.md) - Performance Co-Pilot daemon/client component (`pmdate`) implemented in `pmdate.c`.
- `pmdbg`: [`./pmdbg/README.md`](./pmdbg/README.md) - Performance Co-Pilot daemon/client component (`pmdbg`) implemented in `pmdbg.c`.
- `pmdumptext`: [`./pmdumptext/README.md`](./pmdumptext/README.md) - Performance Co-Pilot daemon/client component (`pmdumptext`) implemented in `pmdumptext.cpp`.
- `pmerr`: [`./pmerr/README.md`](./pmerr/README.md) - Performance Co-Pilot daemon/client component (`pmerr`) implemented in `pmerr.c`.
- `pmfind`: [`./pmfind/README.md`](./pmfind/README.md) - Performance Co-Pilot daemon/client component (`pmfind`) implemented in `source.h, pmfind.c, nosource.c, pmfind_check.sh`.
- `pmgadgets`: [`./pmgadgets/README.md`](./pmgadgets/README.md) - Performance Co-Pilot daemon/client component (`pmgadgets`) implemented in `global.h, pmgadgets.h, tokens.h, main.cpp`.
- `pmgenmap`: [`./pmgenmap/README.md`](./pmgenmap/README.md) - Performance Co-Pilot daemon/client component (`pmgenmap`) implemented in `pmgenmap.sh`.
- `pmgetopt`: [`./pmgetopt/README.md`](./pmgetopt/README.md) - Performance Co-Pilot daemon/client component (`pmgetopt`) implemented in `pmgetopt.c`.
- `pmhostname`: [`./pmhostname/README.md`](./pmhostname/README.md) - Performance Co-Pilot daemon/client component (`pmhostname`) implemented in `pmhostname.c`.
- `pmie`: [`./pmie/README.md`](./pmie/README.md) - Performance Co-Pilot daemon/client component (`pmie`) implemented in `pmie2col.sh, pmie_check.sh, pmie_daily.sh, pmie_farm.sh`.
- `pmieconf`: [`./pmieconf/README.md`](./pmieconf/README.md) - Performance Co-Pilot daemon/client component (`pmieconf`) implemented in `rules.h, pmieconf.c, io.c, rate-syscalls.c`.
- `pmiestatus`: [`./pmiestatus/README.md`](./pmiestatus/README.md) - Performance Co-Pilot daemon/client component (`pmiestatus`) implemented in `pmiestatus.c`.
- `pminfo`: [`./pminfo/README.md`](./pminfo/README.md) - Implements the `pminfo` command-line utility for querying and displaying PCP performance metric names, PMIDs, descriptors, values, event records, help text, labels, and SHA1 time-series identifiers from hosts, archives, or local contexts.
- `pmjson`: [`./pmjson/README.md`](./pmjson/README.md) - Performance Co-Pilot daemon/client component (`pmjson`) implemented in `pmjson.c`.
- `pmlc`: [`./pmlc/README.md`](./pmlc/README.md) - Performance Co-Pilot daemon/client component (`pmlc`) implemented in `pmlc.h, pmlc.c, actions.c, util.c`.
- `pmlock`: [`./pmlock/README.md`](./pmlock/README.md) - Performance Co-Pilot daemon/client component (`pmlock`) implemented in `pmlock.c`.
- `pmlogbasename`: [`./pmlogbasename/README.md`](./pmlogbasename/README.md) - PCP archive management and maintenance utility (`pmlogbasename`) operating on `pmlogger` archive volumes (`pmlogbasename.c`).
- `pmlogcheck`: [`./pmlogcheck/README.md`](./pmlogcheck/README.md) - PCP archive management and maintenance utility (`pmlogcheck`) operating on `pmlogger` archive volumes (`logcheck.h, pmlogcheck.c, pass0.c, pass1.c`).
- `pmlogconf`: [`./pmlogconf/README.md`](./pmlogconf/README.md) - PCP archive management and maintenance utility (`pmlogconf`) operating on `pmlogger` archive volumes (`pmlogconf.h, util.h, pmlogconf.c, pmrepconf.c`).
- `pmlogdump`: [`./pmlogdump/README.md`](./pmlogdump/README.md) - PCP archive management and maintenance utility (`pmlogdump`) operating on `pmlogger` archive volumes (`pmlogdump.c`).
- `pmlogextract`: [`./pmlogextract/README.md`](./pmlogextract/README.md) - PCP archive management and maintenance utility (`pmlogextract`) operating on `pmlogger` archive volumes (`logger.h, pmlogextract.c, error.c, metriclist.c`).
- `pmlogger`: [`./pmlogger/README.md`](./pmlogger/README.md) - PCP archive management and maintenance utility (`pmlogger`) operating on `pmlogger` archive volumes (`pmlogger_check.sh, pmlogger_daily.sh, pmlogger_daily_report.sh, pmlogger_farm.sh`).
- `pmloglabel`: [`./pmloglabel/README.md`](./pmloglabel/README.md) - PCP archive management and maintenance utility (`pmloglabel`) operating on `pmlogger` archive volumes (`pmloglabel.c`).
- `pmlogmv`: [`./pmlogmv/README.md`](./pmlogmv/README.md) - PCP archive management and maintenance utility (`pmlogmv`) operating on `pmlogger` archive volumes (`pmlogmv.c, pmlogmv.sh`).
- `pmlogpaste`: [`./pmlogpaste/README.md`](./pmlogpaste/README.md) - PCP archive management and maintenance utility (`pmlogpaste`) operating on `pmlogger` archive volumes (`pmlogpaste.c`).
- `pmlogpush`: [`./pmlogpush/README.md`](./pmlogpush/README.md) - PCP archive management and maintenance utility (`pmlogpush`) operating on `pmlogger` archive volumes (`pmlogpush.c`).
- `pmlogredact`: [`./pmlogredact/README.md`](./pmlogredact/README.md) - PCP archive management and maintenance utility (`pmlogredact`) operating on `pmlogger` archive volumes (`pmlogredact.sh`).
- `pmlogreduce`: [`./pmlogreduce/README.md`](./pmlogreduce/README.md) - PCP archive management and maintenance utility (`pmlogreduce`) operating on `pmlogger` archive volumes (`pmlogreduce.h, pmlogreduce.c, dometric.c, indom.c`).
- `pmlogrewrite`: [`./pmlogrewrite/README.md`](./pmlogrewrite/README.md) - PCP archive management and maintenance utility (`pmlogrewrite`) operating on `pmlogger` archive volumes (`logger.h, pmlogrewrite.c, indom.c, label.c`).
- `pmlogsize`: [`./pmlogsize/README.md`](./pmlogsize/README.md) - PCP archive management and maintenance utility (`pmlogsize`) operating on `pmlogger` archive volumes (`logsize.h, index.c, pmlogsize.c, data.c`).
- `pmlogsummary`: [`./pmlogsummary/README.md`](./pmlogsummary/README.md) - PCP archive management and maintenance utility (`pmlogsummary`) operating on `pmlogger` archive volumes (`pmlogsummary.c, pmdiff.sh`).
- `pmns`: [`./pmns/README.md`](./pmns/README.md) - Performance Co-Pilot daemon/client component (`pmns`) implemented in `pmnsutil.h, pmnsdel.c, pmnsmerge.c, pmnsutil.c`.
- `pmpost`: [`./pmpost/README.md`](./pmpost/README.md) - Performance Co-Pilot daemon/client component (`pmpost`) implemented in `pmpost.c`.
- `pmprobe`: [`./pmprobe/README.md`](./pmprobe/README.md) - Performance Co-Pilot daemon/client component (`pmprobe`) implemented in `pmprobe.c`.
- `pmproxy`: [`./pmproxy/README.md`](./pmproxy/README.md) - Intermediate blueprint grouping `src/pmproxy` subdirectories (src) within Performance Co-Pilot.
- `pmpython`: [`./pmpython/README.md`](./pmpython/README.md) - Performance Co-Pilot daemon/client component (`pmpython`) implemented in `pmpython.c`.
- `pmquery`: [`./pmquery/README.md`](./pmquery/README.md) - Performance Co-Pilot daemon/client component (`pmquery`) implemented in `pmquery.h, main.cpp, pmquery.cpp`.
- `pmrep`: [`./pmrep/README.md`](./pmrep/README.md) - Performance Co-Pilot daemon/client component (`pmrep`) implemented in `pmrep.py`.
- `pmsearch`: [`./pmsearch/README.md`](./pmsearch/README.md) - Performance Co-Pilot daemon/client component (`pmsearch`) implemented in `pmsearch.c, pmsearch_daily.sh`.
- `pmseries`: [`./pmseries/README.md`](./pmseries/README.md) - Performance Co-Pilot daemon/client component (`pmseries`) implemented in `pmseries.c, pmseries_import.py`.
- `pmsignal`: [`./pmsignal/README.md`](./pmsignal/README.md) - Performance Co-Pilot daemon/client component (`pmsignal`) implemented in `pmsignal.sh`.
- `pmsleep`: [`./pmsleep/README.md`](./pmsleep/README.md) - Performance Co-Pilot daemon/client component (`pmsleep`) implemented in `pmsleep.c`.
- `pmsnap`: [`./pmsnap/README.md`](./pmsnap/README.md) - Performance Co-Pilot daemon/client component (`pmsnap`) implemented in `pmsnap.sh`.
- `pmsocks`: [`./pmsocks/README.md`](./pmsocks/README.md) - Performance Co-Pilot daemon/client component (`pmsocks`) implemented in `pmsocks.sh`.
- `pmstat`: [`./pmstat/README.md`](./pmstat/README.md) - Performance Co-Pilot daemon/client component (`pmstat`) implemented in `pmstat.c`.
- `pmstore`: [`./pmstore/README.md`](./pmstore/README.md) - Performance Co-Pilot daemon/client component (`pmstore`) implemented in `pmstore.c`.
- `pmtime`: [`./pmtime/README.md`](./pmtime/README.md) - Performance Co-Pilot daemon/client component (`pmtime`) implemented in `aboutdialog.h, console.h, pmtime.h, pmtimearch.h`.
- `pmtrace`: [`./pmtrace/README.md`](./pmtrace/README.md) - Performance Co-Pilot daemon/client component (`pmtrace`) implemented in `pmtrace.c`.
- `pmval`: [`./pmval/README.md`](./pmval/README.md) - Performance Co-Pilot daemon/client component (`pmval`) implemented in `pmval.h, pmval.c, event.c`.
- `pmview`: [`./pmview/README.md`](./pmview/README.md) - Performance Co-Pilot daemon/client component (`pmview`) implemented in `barmod.h, barobj.h, baseobj.h, colorlist.h`.
- `procmemstat`: [`./procmemstat/README.md`](./procmemstat/README.md) - PCP component `src/procmemstat`: procmemstat - sample, simple PMAPI client to report your own memory (`procmemstat.c`).
- `python`: [`./python/README.md`](./python/README.md) - CPython C extension modules (`pmapi.c`, `pmda.c`, `mmv.c`, `pmi.c`, `pmgui.c`) and packaging scripts (`setup.py`) exposing PCP libraries to Python.
- `reboot-init`: [`./reboot-init/README.md`](./reboot-init/README.md) - System boot initialization script (`reboot-init.sh`) that creates and sets permissions on temporary and transient PCP run directories (`/var/run/pcp`) after a system reboot.
- `runaspcp`: [`./runaspcp/README.md`](./runaspcp/README.md) - Privilege-dropping wrapper utility (`runaspcp`) that switches effective user and group identity to the unprivileged `pcp` account before executing a target command (`runaspcp.c`).
- `telnet-probe`: [`./telnet-probe/README.md`](./telnet-probe/README.md) - PCP component `src/telnet-probe`: Lightweight telnet clone for shping and espping PMDAs. (`telnet-probe.c`).
- `vllmbench2pcp`: [`./vllmbench2pcp/README.md`](./vllmbench2pcp/README.md) - Archive importer utility (`vllmbench2pcp`) converting `vllmbench` performance data into PCP archive logs (`vllmbench2pcp.py`).
- `win32ctl`: [`./win32ctl/README.md`](./win32ctl/README.md) - Intermediate blueprint grouping `src/win32ctl` subdirectories (eventlog, include, services, setevent) within Performance Co-Pilot.
- `zabbix-agent`: [`./zabbix-agent/README.md`](./zabbix-agent/README.md) - Intermediate blueprint grouping `src/zabbix-agent` subdirectories (src) within Performance Co-Pilot.

## Interface

- From `./include/`: `[pmapi.h:PMAPI_VERSION_4]` — Public Performance Metrics Application Programming Interface (PMAPI) contract
- From `./include/`: `[pmda.h:PMDA_INTERFACE_LATEST]` — Performance Metrics Domain Agent (PMDA) DSO and daemon ABI contract
- From `./libpcp/`: `[context.c:pmNewContext]` — Core PMAPI context lifecycle, PDU wire protocol, PMNS resolution, and archive reading
- From `./libpcp_pmda/`: `[mainloop.c:pmdaMain]` — PMDA PDU dispatch loop, callback registration, and instance domain cache helpers
- From `./libpcp_web/`: `[webgroup.c:pmWebGroupSetup]` — Asynchronous web API, PMSeries time-series query engine, and Valkey/Redis slot management
- From `./pmcd/`: `[pmcd.c:main]` — Central Performance Metrics Collection Daemon coordinating client connections and PMDAs
- From `./pmlogger/`: `[pmlogger.c:main]` — Performance metrics archive logging daemon
- From `./pmie/`: `[pmie.c:main]` — Rule-based Performance Metrics Inference Engine
- From `./pmproxy/`: `[pmproxy.c:main]` — REST/WebAPI, pmseries, and PCP wire protocol proxy daemon
- From `./pmdas/`: `[pmdas]` — Collection of platform, kernel, hardware, database, and application Domain Agents
- From `./pcp/`: `[pcp.sh:getopts]` — Unified `pcp(1)` command-line front-end and `pcp-*` monitoring subtools

## Invariants

- From `./libpcp/`: `[internal.h:c_lock]` — Lock acquisition hierarchy (`contexts_lock` -> `c_lock` -> `pmns_lock`) must be preserved across PMAPI calls
- From `./include/`: `[pmda.h:pmdaResult]` — PMDA interface versions >= `PMDA_INTERFACE_2` must return `pmdaResult` structures matching negotiated domain version
- From `./pmcd/`: `[pmcd.c:ParseInitAgents]` — PMDA domain numbers in `pmcd.conf` must be unique per active agent instance
- From `./pmlogger/`: `[checks.c:chk_one]` — Archive temporal metadata, label sets, and metric descriptors (`pmDesc`) must remain consistent across volume switches

## Side Effects

- From `./pmcd/`: `[pmcd.c:ClientLoop]` — Listens on TCP/Unix domain sockets (`$PCP_PORT`, default 44321) and spawns/communicates with PMDA child processes or DSOs
- From `./pmlogger/`: `[pmlogger.c:do_work]` — Writes multi-volume PCP archive files (`.index`, `.meta`, `.0`, ...) under `$PCP_LOG_DIR/pmlogger`
- From `./libpcp_mmv/`: `[mmv_stats.c:mmv_stats_init]` — Creates and memory-maps shared instrumentation files under `$PCP_TMP_DIR/mmv`
- From `./pmproxy/`: `[server.c:proxylog]` — Binds HTTP/HTTPS/RESP/PCP proxy sockets (default port 44322) and queries time-series backend servers

## Verification

- Run: `cd qa && ./check`

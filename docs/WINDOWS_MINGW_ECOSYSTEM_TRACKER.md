# PCP Windows (MinGW-w64) Full Upstream Ecosystem Uplift — Gated Execution Tracker

- **Plan Specification:** `windows_mingw_ecosystem_uplift_plan.md`
- **Target Repository:** `c:\Users\adm1xrw\Projects\External\pcp`
- **Core Architectural Constraint:**
  - **Zero Translations & Zero Parallel Windows-Only Tools:** Every tool, library, C extension, exporter, and PMDA is built directly from its canonical upstream source directory (`src/*` and `src/pmdas/*`) using existing `libpcp` Win32/MinGW capabilities or minimal `#ifdef IS_MINGW` extensions.
  - **MSI Packaging Policy:** Bundle all native C/C++/ncurses/Qt binaries and their required MinGW64 runtime DLLs in `build/windows/pcp.wxs.in`, and ship compiled Python `.pyd` C-extensions, `pcp` Python modules, `pcp2*`/`pmrep` CLI scripts, and Python PMDAs in the MSI without embedding a 250 MB Python interpreter distribution.
- **Methodology:** Kent Beck *Tidy First* (structural preparation committed separately from behavioral implementation) + **5-Lens Adversarial Review & Remediation** at every gate.

---

## Gate Summary Matrix

| Gate | Title | Primary Upstream Directories | Status |
| :--- | :--- | :--- | :--- |
| **Gate 1** | Unbuilt Cross-Platform C PMDAs & Daemons (`summary`, `logger`, `pipe`, `trace`, `shping`, `weblog`, `cisco`, `txmon`, `apache`, `mailq`, `sendmail`, `sample`, `simple`, `trivial`, `mmv`, `pmimport`, `nvidia`, `valkey`) + `pmlogconf` | `src/pmdas/{summary,logger,pipe,trace,shping,weblog,cisco,txmon,apache,mailq,sendmail,sample,simple,trivial,mmv,pmimport,nvidia,valkey}`, `src/pmlogconf` | `[x] COMPLETE` |
| **Gate 2** | Upstream C `ncursesw` TUI Tools (`pcp-htop`, `pcp-atop`, `pcp-atopsar`) | `src/pcp/htop`, `src/pcp/atop`, `configure.ac` | `[x] COMPLETE` |
| **Gate 3** | Upstream Python 3 C-API Extension Modules (`cpmapi`, `cpmda`, `cpmgui`, `cpmi`, `cmmv`) & `pmpython` | `src/python`, `src/pmpython`, `configure.ac` | `[x] COMPLETE` |
| **Gate 4** | Upstream Python CLI Tools, Exporters (`pmrep`, `pcp2*`, `pcp-*` subcommands) & Cross-Platform Python PMDAs | `src/pmrep`, `src/pcp2*`, `src/pcp/{dstat,free,uptime,mpstat,iostat,pidstat,ps,ss,verify}`, `src/pmdas/{openmetrics,opentelemetry,elasticsearch,mongodb,mssql,netcheck,rabbitmq,haproxy,uwsgi,unbound,chrony}` | `[x] COMPLETE` |
| **Gate 5** | Upstream Qt C++ Suite (`libpcp_qmc`, `libpcp_qed`, `libpcp_qwt`, `pmdumptext`, `pmchart`, `pmtime`, `pmquery`, `pmsnap`) | `src/libpcp_{qmc,qed,qwt}`, `src/pmdumptext`, `src/pmchart`, `src/pmtime`, `src/pmquery`, `src/pmsnap` | `[x] COMPLETE` |
| **Gate 6** | WiX MSI Packaging (`build/windows/pcp.wxs.in`), Clean-Clone Verification & Documentation Update | `build/windows/pcp.wxs.in`, `build/windows/GNUmakefile`, `INSTALL.md`, `build/windows/README.md` | `[x] COMPLETE` |

---

## Detailed Gate Checklists

### Gate 1: Unbuilt Cross-Platform C PMDAs, Daemons & `pmlogconf`
- [x] **Phase A — Tidy First (Structural):**
  - [x] Normalize `$(EXECSUFFIX)` and `$(DSOSUFFIX)` in `src/pmdas/{apache,mailq,sendmail,sample,simple,trivial,mmv,pmimport}/GNUmakefile` and verify missing POSIX-to-MinGW header macros in `src/include/pcp/platform_defs.h`.
  - [x] Commit structural cleanup separately before behavioral changes (`16dbd94cd9`).
- [x] **Phase B — Implementation (Behavioral):**
  - [x] Enable `src/pmdas/summary` (`summary.exe`) on `TARGET_OS == mingw`.
  - [x] Enable `src/pmdas/logger` (`pmdalogger.exe`) and `src/pmdas/pipe` (`pmdapipe.exe`) on `TARGET_OS == mingw` using portable file/pipe polling.
  - [x] Enable `src/pmdas/trace` (`pmdatrace.exe` and demo clients `app1.exe`, `app2.exe`, `app3.exe`) on `TARGET_OS == mingw`.
  - [x] Enable `src/pmdas/shping` (`shping.exe`), `src/pmdas/weblog` (`weblog.exe`, `check_match.exe`), `src/pmdas/cisco` (`cisco.exe`, `probe.exe`), and `src/pmdas/txmon` (`txmon.exe`, `txrecord.exe`) on `TARGET_OS == mingw`.
  - [x] Enable `src/pmlogconf` template groups installation on `TARGET_OS == mingw`.
- [x] **Phase C — Verification:**
  - [x] Build all enabled C PMDAs and `pmlogconf` groups under MinGW-w64 with zero compiler errors.
  - [x] Smoke-test each newly built C PMDA binary (`--help` / `dbpmda` / `pminfo` metric tree verification).
- [x] **Phase D — 5-Lens Adversarial Review:**
  - [x] Audit process creation (`__pmProcessCreate`/`__pmProcessPipe`), socket/file descriptor cleanup, and Linux/macOS non-regression.
- [x] **Phase E — Remediation & Gate Sign-Off:**
  - [x] Remediate all Critical/High/Medium findings (`__pmProcessTerminate` PID vs HANDLE fix, `cmd.exe /c` shell invocation in `logger`/`pipe` for standalone Windows without MSYS2 on `PATH`, `UnmapViewOfFile` in `txmon.h` `shmctl(IPC_RMID)`, and `comms.c` `sfd -> fd` typo fix) and mark Gate 1 `[x] COMPLETE`.

---

### Gate 2: Upstream C `ncursesw` TUI Tools (`pcp-htop`, `pcp-atop`, `pcp-atopsar`)
- [x] **Phase A — Tidy First (Structural):**
  - [x] Ensure `configure.ac` / `src/include/builddefs.in` populates `LIB_FOR_NCURSESW` (`-lncursesw`) and normalize `$(EXECSUFFIX)` and `$(LN_S)` paths in `src/pcp/htop/GNUmakefile` and `src/pcp/atop/GNUmakefile` (`de828e71ef`).
- [x] **Phase B — Implementation (Behavioral):**
  - [x] Remove `ifneq "$(TARGET_OS)" "mingw"` in `src/pcp/htop/GNUmakefile` and provide isolated MinGW POSIX shims in `src/include/pcp/mingw/` (`pwd.h`, `grp.h`, `langinfo.h`, `sys/ioctl.h`, `sys/mman.h`, `sys/resource.h`, `sys/select.h`, `sys/wait.h`, `htop_mingw.h`) with zero modifications to `vendor/github.com/htop-dev/htop/`.
  - [x] Update `src/pcp/atop/GNUmakefile` (`ifneq (, $(filter linux mingw, $(TARGET_OS)))` when `HAVE_NCURSESW == true`) and wire `SIGALRM`/`setitimer` into `pause()` in `src/include/pcp/mingw/htop_mingw.h`.
- [x] **Phase C — Verification:**
  - [x] Build `src/pcp/htop/pcp-htop.exe` and `src/pcp/atop/pcp-atop.exe` (`pcp-atopsar.exe`) and verify `--version` and live multi-sample CPU telemetry (`pcp-atopsar.exe -c 1 2` and `pcp-atop.exe -P CPU 1 2`).
- [x] **Phase D — 5-Lens Adversarial Review:**
  - [x] Audit terminal state restoration, ncurses wide-character handling, `local.root` fallback existence check, and zero impact on Linux builds.
- [x] **Phase E — Remediation & Gate Sign-Off:**
  - [x] Remediate all Critical/High/Medium findings (`access(path, R_OK) == 0` guard in `various.c` before `setenv("PMNS_DEFAULT", ...)`, `__declspec(selectany)` timer state across translation units, `#undef MAXBYTE`, `.gitignore` updates) and mark Gate 2 `[x] COMPLETE`.

---

### Gate 3: Upstream Python 3 C-API Extension Modules (`src/python`) & `pmpython`
- [x] **Phase A — Tidy First (Structural):**
  - [x] Replace hardcoded Fedora sysroot Python 3.11 paths in `src/python/GNUmakefile` and `src/include/builddefs.in` with `CROSS_COMPILING`-aware native MSYS2 `MINGW64` Python configuration (`afacc6edbf`).
- [x] **Phase B — Implementation (Behavioral):**
  - [x] Build `src/pmpython/pmpython.exe` on `TARGET_OS == mingw` using `__pmProcessExec`.
  - [x] Build all 5 upstream Python C-API extension modules in `src/python` (`cpmapi`, `cpmda`, `cpmgui`, `cpmi`, `cmmv`) and stage the `pcp` Python package (`pmapi.py`, `pmda.py`, `pmgui.py`, `pmi.py`, `mmv.py`, `pmcc.py`, `pmconfig.py`).
  - [x] Export `pmClearFetchGroup` with `PCP_CALL` in `src/include/pcp/pmapi.h`, guard `<sys/socket.h>` under `HAVE_SYS_SOCKET_H` in `src/include/pcp/platform_defs.h.in`, and add Win32 DLL directory & `find_library` resolution in `src/python/pcp/__init__.py`.
- [x] **Phase C — Verification:**
  - [x] Verify `pmpython.exe`, `from pcp import pmapi, pmda, pmgui, pmi, mmv, pmcc, pmconfig`, and live `pmapi.fetchgroup` telemetry against `pmda_windows.dll` (`ncpu= 12 physmem_kb= 16452404`).
- [x] **Phase D — 5-Lens Adversarial Review:**
  - [x] Audit reference counting, GIL handling, ctypes/C-API struct layouts under 64-bit Windows LLP64, CRLF `pmcd.conf` parsing in `connectlocal.c`, and `pmSetProgname(NULL)` initialization in `cpmapi`.
- [x] **Phase E — Remediation & Gate Sign-Off:**
  - [x] Remediate all Critical/High/Medium findings (`pmRecordSetup.restype = c_void_p` in `pmgui.py`, `connectlocal.c` CRLF `fread` fix, `pmSetProgname(NULL)` in `MOD_INIT(cpmapi)`) and mark Gate 3 `[x] COMPLETE`.

---

### Gate 4: Upstream Python CLI Tools, Exporters (`pmrep`, `pcp2*`, `pcp-*`) & Cross-Platform Python PMDAs
- [x] **Phase A — Tidy First (Structural):**
  - [x] Audit `configure.ac` and `src/GNUmakefile` so `pmrep`, `pcp2*`, `src/pcp/*`, and cross-platform `PYPMDAS` build when `HAVE_PYTHON == true` on `mingw` (`eaed189fe5`).
- [x] **Phase B — Implementation (Behavioral):**
  - [x] Enable and verify upstream Python exporters & CLI tools: `pmrep`, `pcp2json`, `pcp2openmetrics`, `pcp2opentelemetry`, `pcp2graphite`, `pcp2influxdb`, `pcp2xml`, `pcp2zabbix`, `pcp2spark`, `pcp2xlsx`, `pcp2arrow`, `pcp2elasticsearch`, `guidellm2pcp`, `vllmbench2pcp`.
  - [x] Enable and verify upstream `pcp` subcommands in `src/pcp/`: `pcp-dstat`, `pcp-free`, `pcp-uptime`, `pcp-mpstat`, `pcp-iostat`, `pcp-pidstat`, `pcp-ps`, `pcp-ss`, `pcp-verify`, `pcp-meminfo`, `pcp-netstat`, `pcp-numastat`, `pcp-tapestat`.
  - [x] Enable and verify cross-platform Python PMDAs in `src/pmdas/`: `openmetrics`, `opentelemetry`, `elasticsearch`, `mongodb`, `mssql`, `netcheck`, `rabbitmq`, `haproxy`, `uwsgi`, `unbound`, `chrony`, `postgresql`.
- [x] **Phase C — Verification:**
  - [x] Run end-to-end tests of `pmrep`, `pcp2json`, `pcp2openmetrics`, `pcp2opentelemetry`, `pcp-dstat`, `pcp-free`, and `pcp-uptime` against live PCP metrics on Windows.
- [x] **Phase D — 5-Lens Adversarial Review:**
  - [x] Audit `pmconfig.py` / `pmapi.py` timezone handling on Windows (`get_current_tz()` space squashing), `sitecustomize.py` scoping (`sys.platform == 'win32'`), `pmLookupText` fallback in `pcp2openmetrics`/`pcp2opentelemetry`, native PMNS `irq.hard`/`irq.soft` aliases in `pmns.kernel` to avoid nested derived metrics in `pcp-dstat`, and zero Linux regression.
- [x] **Phase E — Remediation & Gate Sign-Off:**
  - [x] Remediate all Critical/High/Medium findings and mark Gate 4 `[x] COMPLETE`.

---

### Gate 5: Upstream Qt C++ Suite (`libpcp_qmc`, `libpcp_qed`, `libpcp_qwt`, `pmdumptext`, `pmchart`, `pmtime`, `pmquery`, `pmsnap`)
- [x] **Phase A — Tidy First (Structural):**
  - [x] Update `configure.ac` and `src/include/builddefs.in` so `qmake` (`mingw-w64-x86_64-qt5-base` / `mingw-w64-x86_64-qt5-svg`) is detected automatically on `TARGET_OS == mingw` and `BINARY` / `images` / `$(EXECSUFFIX)` targets handle MinGW (`2fd51b3013`).
- [x] **Phase B — Implementation (Behavioral):**
  - [x] Build `src/libpcp_qwt`, `src/libpcp_qmc`, and `src/libpcp_qed` static Qt support libraries under MinGW-w64.
  - [x] Build `src/pmdumptext` (`pmdumptext.exe`) with `-L` (`PMOPT_LOCALPMDA`) and `-K` (`PMOPT_SPECLOCAL`) support.
  - [x] Build `src/pmtime` (`pmtime.exe`), `src/pmquery` (`pmquery.exe`), `src/pmsnap`, and `src/pmchart` (`pmchart.exe`).
- [x] **Phase C — Verification:**
  - [x] Verify `pmdumptext.exe -L -s 2 -t 0.5 hinv.ncpu mem.physmem kernel.all.cpu.user`, `pmchart.exe -V`, `pmtime.exe -V`, `pmquery.exe`, and `pmchart.exe -L -C -c ...` across all 6 Windows `.pmchart` views (`WindowsSystemOverview`, `WindowsMemoryAndPools`, `WindowsStorageAndMiniFilters`, `WindowsETWLatencyAndNetwork`, `WindowsHardwareAndThermals`, `WindowsHyperVVirtualization`).
- [x] **Phase D — 5-Lens Adversarial Review:**
  - [x] Audit `pmtime` stdout port handshake under Qt5 (`write(fileno(stdout), name, sts)` without trailing NUL byte and `.remove(QChar('\0')).trimmed()`), `TimeControl::quit()` signal disconnection (`readyReadStandardOutput()`) and `waitForFinished(500)` / `kill()` cleanup on Windows, `timeval.tv_sec` LLP64 32-bit `long` overflow (`PM_MAX_TIME_T` vs `INT_MAX`), CRLF view parsing in `view.cpp` (`getwd`), and `QmcGroup` timezone initialization across multiple instances.
- [x] **Phase E — Remediation & Gate Sign-Off:**
  - [x] Remediate all Critical/High/Medium findings and mark Gate 5 `[x] COMPLETE`.

---

### Gate 6: WiX MSI Packaging (`build/windows/pcp.wxs.in`), Clean-Clone Verification & Documentation Update
- [x] **Phase A — Tidy First (Structural):**
  - [x] Structure `build/windows/pcp.wxs.in` and `build/windows/GNUmakefile` staging rules into clean component groups for the new C PMDAs, ncurses TUI tools, Qt C++ applications + Qt5 runtime DLLs, and Python C-API `.pyd` modules / exporters / PMDAs (`59916d4b19`).
- [x] **Phase B — Implementation (Behavioral):**
  - [x] Add all newly built native binaries (`pcp-htop.exe`, `pcp-atop.exe`, `pcp-atopsar.exe`, `pmdumptext.exe`, `pmchart.exe`, `pmtime.exe`, `pmquery.exe`, `pmsnap`, `pmpython.exe`, C PMDA binaries/DLLs) and their required MinGW64 DLLs (`libncursesw6.dll`, `Qt5Core.dll`, `Qt5Gui.dll`, `Qt5Widgets.dll`, `Qt5Network.dll`, `Qt5PrintSupport.dll`, `Qt5Svg.dll`, `bin/platforms/qwindows.dll`, etc.) to `build/windows/pcp.wxs.in` (`5901d20359`).
  - [x] Package the compiled Python C-extension `.pyd` modules, `pcp` Python library, `sitecustomize.py`, `pcp2*`/`pmrep`/`pcp-*` scripts, and Python PMDAs in the MSI without bundling a 250 MB Python interpreter distribution.
  - [x] Update `INSTALL.md` and `build/windows/README.md` in place (`AGENTS.md` Rule 2 & Rule 3) with the additional MSYS2 packages (`mingw-w64-x86_64-ncurses`, `mingw-w64-x86_64-python`, `mingw-w64-x86_64-python-setuptools`, `mingw-w64-x86_64-qt5-base`, `mingw-w64-x86_64-qt5-svg`) and updated `./configure` flags (`5901d20359`).
- [x] **Phase C — Clean-Clone Verification (`AGENTS.md` Rule 2):**
  - [x] Clone the pushed repository into a clean directory with `git clone -c core.autocrlf=false`, run `./configure`, `make default_pcp`, and `make -C build/windows pack_pcp`, extract the resulting MSI (`pcp-7.2.4-1.msi`, 46 MB) into a space-containing path (`...\Performance Co-Pilot`), and verify `pminfo.exe`, `pcp-htop.exe`, `pcp-atopsar.exe`, `pmdumptext.exe`, `pmchart.exe`, and `pmrep.py` without MSYS2 on `PATH`.
- [x] **Phase D — 5-Lens Adversarial Review & Final Remediation:**
  - [x] Perform final 5-lens audit across the entire 6-gate series, remediate findings (`import sys` in `src/python/setup.py` @ `517690380a`, `pmquery.exe` lookup in `src/pmchart/main.cpp` and `src/pmtime/main.cpp` @ `2c93e5e58c`, `.dll` extension priority in `src/python/pcp/__init__.py` to avoid matching `bin/pcp` wrapper script in MSI layout, `unsetenv("PCP_STDERR")` for `pmchart -C` CLI check mode in `src/pmchart/main.cpp`, and Windows drive-letter `C:/` path detection in `src/pmchart/view.cpp`), push additive commits to `origin`, and mark Gate 6 `[x] COMPLETE`.

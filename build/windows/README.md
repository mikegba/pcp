# Building & Packaging Performance Co-Pilot (PCP) on Windows (MinGW-w64 & WiX `wixl`)

This directory (`build/windows`) contains the WiX packaging definitions (`pcp.wxs.in`, `GNUmakefile`, `pcp.conf`, `pmcd.conf`, `pcp.manifest`) and documentation for building and packaging PCP for 64-bit Windows 10/11 and Windows Server 2016–2025.

---

## 1. Toolchain & Package Prerequisites

PCP supports both **Linux-hosted MinGW-w64 cross-compilation** (see [`build/ci/platforms/fedora42-mingw-container.yml`](file:///c:/Users/adm1xrw/Projects/External/pcp/build/ci/platforms/fedora42-mingw-container.yml)) and **native Windows compilation via MSYS2 (`MINGW64`)**.

### Native Windows (MSYS2 `MINGW64`) Setup

1. **Install MSYS2 (No Administrator Rights Required):**
   Install via WinGet (`winget install --id MSYS2.MSYS2 --accept-source-agreements --accept-package-agreements`) or download `https://www.msys2.org/` (`msys2-base-x86_64-latest.sfx.exe` for portable non-admin extraction to `C:\msys64` or `C:\Users\<user>\msys64`).

2. **Initialize & Perform the Mandatory Two-Stage Core Upgrade:**
   On a fresh MSYS2 installation, always run two passes of `pacman -Syu --noconfirm` before installing toolchain packages (Pass 1 updates `msys2-runtime`, `bash`, and `pacman`; Pass 2 updates the remaining base system and package databases):
   ```powershell
   C:\msys64\usr\bin\bash.exe -lc "pacman -Syu --noconfirm"
   C:\msys64\usr\bin\bash.exe -lc "pacman -Syu --noconfirm"
   ```

3. **Install the Exact Required MSYS2 & `MINGW64` Packages:**
   ```bash
   pacman -S --needed --noconfirm \
     git make autoconf automake libtool bison flex perl \
     diffutils patch tar gzip xz sed gawk grep which pkgconf \
     mingw-w64-x86_64-gcc \
     mingw-w64-x86_64-binutils \
     mingw-w64-x86_64-headers \
     mingw-w64-x86_64-crt \
     mingw-w64-x86_64-winpthreads \
     mingw-w64-x86_64-pkgconf \
     mingw-w64-x86_64-zlib \
     mingw-w64-x86_64-xz \
     mingw-w64-x86_64-libsystre \
     mingw-w64-x86_64-libuv \
     mingw-w64-x86_64-openssl \
     mingw-w64-x86_64-sqlite3 \
     mingw-w64-x86_64-ncurses \
     mingw-w64-x86_64-python \
     mingw-w64-x86_64-python-setuptools \
     mingw-w64-x86_64-python-requests \
     mingw-w64-x86_64-qt5-base \
     mingw-w64-x86_64-qt5-svg \
     mingw-w64-ucrt-x86_64-msitools
   ```
   - **Why `perl` is explicit:** Starting with MSYS2 `20260927`, `perl` is no longer pre-installed in the base image and is required by PCP build scripts and man/help generation.
   - **Why `mingw-w64-ucrt-x86_64-msitools` is used for `wixl`:** MSYS2 relocated `msitools` (`wixl.exe`) from the `mingw64` repo to `ucrt64` (`/ucrt64/bin/wixl.exe`). `build/windows/GNUmakefile` automatically discovers `/ucrt64/bin/wixl` at packaging time while keeping `/ucrt64/bin` out of the `MINGW64` compiler `PATH`.
   - **Avoid unbundled optional libraries:** Do not install optional libraries such as `mingw-w64-x86_64-readline` or `mingw-w64-x86_64-cyrus-sasl` into `/mingw64` unless you also stage their DLLs.

4. **Clone with `LF` Line Endings (`core.autocrlf=false`):**
   MSYS2 `/bin/sh`, `awk`, `sed`, `bison`, and `m4` require Unix `LF` line terminators in `configure`, `src/libpcp/src/mk.exports`, and helper scripts:
   ```bash
   git clone -c core.autocrlf=false https://github.com/mikegba/pcp.git
   ```
   If you already cloned the repository on Windows with `core.autocrlf=true` (`CRLF` working tree), normalize the checkout cleanly in place before running `./configure`:
   ```bash
   git config --local core.autocrlf false
   git rm --cached -r .
   git reset --hard
   ```

---

## 2. Configuring & Building PCP under MSYS2 `MINGW64`

Set `MSYSTEM=MINGW64` (in the parent PowerShell/cmd environment before starting `bash.exe`, or by launching `mingw64.exe` / `msys2_shell.cmd -mingw64` so `msys-2.0.dll` initializes `uname -s` to `MINGW64_NT` at process startup) and isolate `PATH` so `/mingw64/bin` and `/usr/bin` precede Windows system directories (preventing external toolchains such as WinLibs, Strawberry Perl, or `/ucrt64/bin` from shadowing `/mingw64/bin/gcc`):

```bash
export MSYSTEM=MINGW64
export PATH="/mingw64/bin:/usr/bin:/c/Windows/System32:/c/Windows"

./configure --prefix=/mingw64 --build=x86_64-w64-mingw32 --host=x86_64-w64-mingw32 --disable-ssp
make default_pcp
```

### Key MinGW-w64 Configuration Notes
- **`config.mingw`:** Automatically sourced by `configure` whenever `target_os = mingw` to pre-seed LLP64 type sizes and `printf_fmt_int64="I64d"`.
- **Windows 10/11 API Target (`_WIN32_WINNT=0x0A00`):** Set in `configure.ac` along with `-DWIN32_LEAN_AND_MEAN` so modern IP Helper (`GetIfTable2`, `GetPerTcpConnectionEStats`) and NT APIs compile cleanly without `<winsock.h>` / `<winsock2.h>` header ordering conflicts.
- **Symlinked External Sources (`uv_callback.{c,h}`):** On Windows without Developer Mode, `$(LN_S)` copies files (`cp -pR`). If `src/external/uv_callback.{c,h}` is updated by git, remove `src/libpcp_web/src/uv_callback.*` and `src/pmproxy/src/uv_callback.*` before rebuilding `libpcp_web` and `pmproxy`.

---

## 3. Building the Dual-Privilege WiX MSI Installer (`pcp-<version>.msi`)

Once the binaries and PMDAs ([`src/pmdas/windows/README`](../../src/pmdas/windows/README), [`src/pmdas/etw/README`](../../src/pmdas/etw/README), and `src/pmdas/windows_sockets`) are built, generate the `.msi` package using `wixl` (`mingw-w64-ucrt-x86_64-msitools`, automatically detected at `/ucrt64/bin/wixl` or on `PATH`):

```bash
make -C build/windows pack_pcp
```

### Dual-Privilege MSI Installation Modes
- **Elevated / System-Wide Installation (Administrator):**
  ```powershell
  msiexec /i build\windows\pcp-7.2.4-1.msi
  ```
  Installs to `C:\Program Files\Performance Co-Pilot` and registers `pmcd` as a Windows Service (`SeDebugPrivilege` and TCP ESTATS enabled).
- **Non-Elevated / Per-User Installation (Standard User, No UAC Prompt):**
  ```powershell
  msiexec /i build\windows\pcp-7.2.4-1.msi MSIINSTALLPERUSER=1
  ```
  Installs to `%LOCALAPPDATA%\Programs\Performance Co-Pilot` without requiring Administrator privileges.

---

## 4. Automated GitHub Actions CI/CD Workflow

The repository includes [`.github/workflows/windows-msi.yml`](../../.github/workflows/windows-msi.yml), which automates the native MSYS2 `MINGW64` clean-clone build on `windows-latest`:
1. Installs the required `MINGW64` toolchain, `ncurses`, `python`, `qt5-base`/`qt5-svg`, and `msitools` (`wixl`) packages via `msys2/setup-msys2@v2`.
2. Runs `./configure --prefix=/mingw64 --build=x86_64-w64-mingw32 --host=x86_64-w64-mingw32 --disable-ssp`, `make default_pcp`, and `make -C build/windows pack_pcp`.
3. Extracts the resulting `.msi` into a space-containing directory (`C:\pcp-msi-smoke\Performance Co-Pilot`) and runs standalone smoke tests across `pminfo.exe`, `pcp-htop.exe`, `pcp-atopsar.exe`, `pmdumptext.exe`, `pmchart.exe -L -C -C -c WindowsSystemOverview`, and `pmrep.py`.
4. Publishes `build/windows/pcp-*-1.msi` as the `pcp-windows-x64-msi` workflow artifact.

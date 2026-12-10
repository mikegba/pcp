# Building & Packaging Performance Co-Pilot (PCP) on Windows (MinGW-w64 & WiX `wixl`)

This directory (`build/windows`) contains the WiX packaging definitions (`pcp.wxs.in`, `GNUmakefile`, `pcp.conf`, `pmcd.conf`, `pcp.manifest`) and documentation for building and packaging PCP for 64-bit Windows 10/11 and Windows Server 2016–2025.

---

## 1. Toolchain & Package Prerequisites

PCP supports both **Linux-hosted MinGW-w64 cross-compilation** (see [`build/ci/platforms/fedora42-mingw-container.yml`](file:///c:/Users/adm1xrw/Projects/External/pcp/build/ci/platforms/fedora42-mingw-container.yml)) and **native Windows compilation via MSYS2 (`MINGW64`)**.

### Native Windows (MSYS2 `MINGW64`) Setup
Install MSYS2 (`https://www.msys2.org/`, either via the standard installer or by extracting `msys2-base-x86_64-latest.sfx.exe` for non-admin installation) and install the required packages:

```bash
pacman -S --needed --noconfirm \
  git make autoconf automake libtool bison flex perl \
  diffutils patch tar gzip xz sed gawk grep which pkgconf \
  mingw-w64-x86_64-gcc \
  mingw-w64-x86_64-binutils \
  mingw-w64-x86_64-headers-git \
  mingw-w64-x86_64-crt-git \
  mingw-w64-x86_64-winpthreads-git \
  mingw-w64-x86_64-pkgconf \
  mingw-w64-x86_64-zlib \
  mingw-w64-x86_64-xz \
  mingw-w64-x86_64-libsystre \
  mingw-w64-x86_64-libuv \
  mingw-w64-x86_64-openssl \
  mingw-w64-x86_64-sqlite3 \
  mingw-w64-ucrt-x86_64-msitools
```

> **Line-Ending Note (`core.autocrlf=false`):** Always clone the repository with `LF` line endings preserved (`git clone -c core.autocrlf=false https://github.com/mikegba/pcp.git`) so MSYS2 `/bin/sh`, `awk`, `sed`, `bison`, and `m4` scripts execute without `CRLF` errors.

---

## 2. Configuring & Building PCP under MSYS2 `MINGW64`

Ensure `MSYSTEM=MINGW64` is set and `/mingw64/bin` precedes `/usr/bin` in `PATH`:

```bash
export MSYSTEM=MINGW64
export PATH="/mingw64/bin:/usr/bin:$PATH"

./configure --prefix=/mingw64 --disable-ssp --without-python3
make default_pcp
```

### Key MinGW-w64 Configuration Notes
- **`config.mingw`:** Automatically sourced by `configure` whenever `target_os = mingw` to pre-seed LLP64 type sizes and `printf_fmt_int64="I64d"`.
- **Windows 10/11 API Target (`_WIN32_WINNT=0x0A00`):** Set in `configure.ac` along with `-DWIN32_LEAN_AND_MEAN` so modern IP Helper (`GetIfTable2`, `GetPerTcpConnectionEStats`) and NT APIs compile cleanly without `<winsock.h>` / `<winsock2.h>` header ordering conflicts.
- **Symlinked External Sources (`uv_callback.{c,h}`):** On Windows without Developer Mode, `$(LN_S)` copies files (`cp -pR`). If `src/external/uv_callback.{c,h}` is updated by git, remove `src/libpcp_web/src/uv_callback.*` and `src/pmproxy/src/uv_callback.*` before rebuilding `libpcp_web` and `pmproxy`.

---

## 3. Building the Dual-Privilege WiX MSI Installer (`pcp-<version>.msi`)

Once the binaries and PMDAs (`src/pmdas/windows` and `src/pmdas/windows_sockets`) are built, generate the `.msi` package using `wixl` (`mingw-w64-ucrt-x86_64-msitools`, automatically detected at `/ucrt64/bin/wixl` or on `PATH`):

```bash
make -C build/windows pack_pcp
```

### Dual-Privilege MSI Installation Modes
- **Elevated / System-Wide Installation (Administrator):**
  ```powershell
  msiexec /i build\windows\pcp-7.2.3-1.msi
  ```
  Installs to `C:\Program Files\PCP` and registers `pmcd` as a Windows Service (`SeDebugPrivilege` and TCP ESTATS enabled).
- **Non-Elevated / Per-User Installation (Standard User, No UAC Prompt):**
  ```powershell
  msiexec /i build\windows\pcp-7.2.3-1.msi MSIINSTALLPERUSER=1
  ```
  Installs to `%LOCALAPPDATA%\Programs\PCP` without requiring Administrator privileges.

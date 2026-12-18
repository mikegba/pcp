# dev

## Overview

Development and quick-compile utilities for platform-specific PMDA iteration and local build acceleration.

## Subdirectories & Boundaries

- `darwin`: [`./darwin/README.md`](./darwin/README.md) - Fast-iteration macOS build and test harness for the Darwin PMDA (`pmdadarwin` / `pmda_darwin.dylib`), enabling standalone compilation and local `dbpmda` testing against a pre-existing `Makepkgs` build directory without full system installation (`build-quick.sh, dev-test.sh, setup-local-pcp.sh`).

## Interface

- From `./darwin/`: `[GNUmakefile:all]` — Default make target building `domain.h`, `pmdadarwin`, and `pmda_darwin.dylib`
- From `./darwin/`: `[GNUmakefile:DOMAIN_H]` — Target generating `domain.h` with `#define DARWIN 78`
- From `./darwin/`: `[GNUmakefile:BINARY]` — Target compiling `../../src/pmdas/darwin/*.c` into standalone daemon binary `pmdadarwin`
- From `./darwin/`: `[GNUmakefile:DYLIB]` — Target compiling `../../src/pmdas/darwin/*.c` into shared library `pmda_darwin.dylib` (`-dynamiclib`)
- From `./darwin/`: `[GNUmakefile:test]` — Target running a smoke test (`./pmdadarwin --help | grep -q "Usage:"`) with `DYLD_LIBRARY_PATH` pointing to build tree libraries
- From `./darwin/`: `[GNUmakefile:install]` — Target installing `pmda_darwin.dylib` to local PCP and restarting `pmcd` via `sudo`

## Invariants

- From `./darwin/`: `[GNUmakefile:PCP_BUILD_DIR]` — A versioned `Makepkgs` build directory (`$(TOPDIR)/pcp-*`) and `$(PCP_BUILD_DIR)/src/include/pcp/platform_defs.h` must exist or `GNUmakefile` aborts immediately via `$(error ...)`
- From `./darwin/`: `[setup-local-pcp.sh:BUILD_DIR]` — `setup-local-pcp.sh`, `build-quick.sh`, and `dev-test.sh` require a pre-built `$REPO_ROOT/pcp-*` directory from `./Makepkgs --verbose` or exit with code 1
- From `./darwin/`: `[GNUmakefile:DOMAIN_H]` — Darwin PMDA domain ID is fixed to `78` in generated `domain.h` (`#define DARWIN 78`) and in `dev-test.sh` (`open dso ./pmda_darwin.dylib darwin_init 78`)
- From `./darwin/`: `[dev-test.sh:TEST_FILE]` — `dbpmda` command source precedence in `dev-test.sh` is: (1) CLI argument `$1` if file exists, (2) `$SCRIPT_DIR/.dbpmdarc` if file exists, (3) built-in heredoc commands fetching `hinv.*`, `mem.*`, and `kernel.*` metrics

## Side Effects

- From `./darwin/`: `[GNUmakefile:DOMAIN_H]` — Writes auto-generated `domain.h` in `dev/darwin/`
- From `./darwin/`: `[GNUmakefile:BINARY]` — Compiles and links `pmdadarwin` and `pmda_darwin.dylib` in `dev/darwin/` using `clang`, `CoreFoundation`, `IOKit`, `libpcp`, and `libpcp_pmda`
- From `./darwin/`: `[GNUmakefile:install]` — Runs `sudo cp pmda_darwin.dylib $(PCP_LIB_DIR)/pcp/pmdas/darwin/` and restarts `pmcd` via `sudo pmcd restart` or `sudo launchctl kickstart -k system/org.pcp.pmcd`
- From `./darwin/`: `[setup-local-pcp.sh:LOCAL_VAR]` — Creates `dev/darwin/local-pcp-var/pmns` and `dev/darwin/local-pcp-var/pmdas/darwin`, copies `root_darwin` and optional `help.dir`/`help.pag` from the build tree, and writes `dev/darwin/local-pcp.conf`

## Verification

- Run: `cd qa && ./check`

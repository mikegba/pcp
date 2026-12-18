# darwin

## Overview

Fast-iteration macOS build and test harness for the Darwin PMDA (`pmdadarwin` / `pmda_darwin.dylib`), enabling standalone compilation and local `dbpmda` testing against a pre-existing `Makepkgs` build directory without full system installation (`build-quick.sh, dev-test.sh, setup-local-pcp.sh`).

## Interface

- `[GNUmakefile:all]` — Default make target building `domain.h`, `pmdadarwin`, and `pmda_darwin.dylib`
- `[GNUmakefile:DOMAIN_H]` — Target generating `domain.h` with `#define DARWIN 78`
- `[GNUmakefile:BINARY]` — Target compiling `../../src/pmdas/darwin/*.c` into standalone daemon binary `pmdadarwin`
- `[GNUmakefile:DYLIB]` — Target compiling `../../src/pmdas/darwin/*.c` into shared library `pmda_darwin.dylib` (`-dynamiclib`)
- `[GNUmakefile:test]` — Target running a smoke test (`./pmdadarwin --help | grep -q "Usage:"`) with `DYLD_LIBRARY_PATH` pointing to build tree libraries
- `[GNUmakefile:install]` — Target installing `pmda_darwin.dylib` to local PCP and restarting `pmcd` via `sudo`
- `[GNUmakefile:clean]` — Target removing `pmdadarwin`, `pmda_darwin.dylib`, object files, and `domain.h`
- `[setup-local-pcp.sh:LOCAL_VAR]` — Script (`./setup-local-pcp.sh`) creating a standalone local PCP environment (`local-pcp-var/` and `local-pcp.conf`)
- `[build-quick.sh:SCRIPT_DIR]` — Script (`./build-quick.sh`) running `check-configured`, `check-deps`, `clean`, `all`, and `test` targets
- `[dev-test.sh:DBPMDA]` — Script (`./dev-test.sh [test-commands-file]`) building the Darwin PMDA and running `dbpmda` batch tests against `pmda_darwin.dylib`

## Invariants

- `[GNUmakefile:PCP_BUILD_DIR]` — A versioned `Makepkgs` build directory (`$(TOPDIR)/pcp-*`) and `$(PCP_BUILD_DIR)/src/include/pcp/platform_defs.h` must exist or `GNUmakefile` aborts immediately via `$(error ...)`
- `[setup-local-pcp.sh:BUILD_DIR]` — `setup-local-pcp.sh`, `build-quick.sh`, and `dev-test.sh` require a pre-built `$REPO_ROOT/pcp-*` directory from `./Makepkgs --verbose` or exit with code 1
- `[GNUmakefile:DOMAIN_H]` — Darwin PMDA domain ID is fixed to `78` in generated `domain.h` (`#define DARWIN 78`) and in `dev-test.sh` (`open dso ./pmda_darwin.dylib darwin_init 78`)
- `[dev-test.sh:TEST_FILE]` — `dbpmda` command source precedence in `dev-test.sh` is: (1) CLI argument `$1` if file exists, (2) `$SCRIPT_DIR/.dbpmdarc` if file exists, (3) built-in heredoc commands fetching `hinv.*`, `mem.*`, and `kernel.*` metrics

## Side Effects

- `[GNUmakefile:DOMAIN_H]` — Writes auto-generated `domain.h` in `dev/darwin/`
- `[GNUmakefile:BINARY]` — Compiles and links `pmdadarwin` and `pmda_darwin.dylib` in `dev/darwin/` using `clang`, `CoreFoundation`, `IOKit`, `libpcp`, and `libpcp_pmda`
- `[GNUmakefile:install]` — Runs `sudo cp pmda_darwin.dylib $(PCP_LIB_DIR)/pcp/pmdas/darwin/` and restarts `pmcd` via `sudo pmcd restart` or `sudo launchctl kickstart -k system/org.pcp.pmcd`
- `[setup-local-pcp.sh:LOCAL_VAR]` — Creates `dev/darwin/local-pcp-var/pmns` and `dev/darwin/local-pcp-var/pmdas/darwin`, copies `root_darwin` and optional `help.dir`/`help.pag` from the build tree, and writes `dev/darwin/local-pcp.conf`
- `[dev-test.sh:PCP_CONF]` — Automatically invokes `setup-local-pcp.sh` if `local-pcp.conf` is missing, exports `PCP_CONF` and `DYLD_LIBRARY_PATH`, runs `make clean && make`, and executes `$BUILD_DIR/src/dbpmda/src/dbpmda -e`

## Verification

- Run: `cd qa && ./check`

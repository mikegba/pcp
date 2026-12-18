# pcp2json

## Overview

PCP-to-JSON performance metrics exporter tool (`pcp2json`) built on `pcp.pmapi` and `pcp.pmconfig`, formatting live or archived metric samples into structured JSON or extended JSON-B payloads written to stdout, local files, or remote HTTP POST endpoints (`pcp2json.py`).

## Interface

- `[pcp2json.py:DEFAULT_CONFIG]` — Default config search path list (`./pcp2json.conf`, `$HOME/.pcp2json.conf`, `$HOME/.pcp/pcp2json.conf`, `$PCP_SYSCONF_DIR/pcp2json.conf`)
- `[pcp2json.py:CONFVER]` — Configuration file format version constant (`1`)
- `[pcp2json.py:PCP2JSON]` — Main exporter class orchestrating configuration parsing, PMAPI context setup, metric fetching, JSON formatting, and file/HTTP output
- `[pcp2json.py:PCP2JSON.__init__]` — Initializes supported config directives (`self.keys`), `pmrep`-compatible ignored directives (`self.keys_ignore`), defaults, and `pmConfig`
- `[pcp2json.py:PCP2JSON.options]` — Registers `pmOptions` CLI flags (`-a`/`--archive`, `-h`/`--host`, `-L`/`--local-PMDA`, `-c`/`--config`, `-C`/`--check`, `-F`/`--output-file`, `-e`/`--derived`, `-H`/`--no-header`, `-x`/`--with-extended`, `-X`/`--with-everything`, `-E`/`--exact-types`, `-m`/`--include-labels`, `-u`/`--url`, `-o`/`--http-timeout`, `-U`/`--http-user`, `-p`/`--http-pass`, etc.)
- `[pcp2json.py:PCP2JSON.option_override]` — Overrides standard PCP short options (`g`, `H`, `K`, `n`, `N`, `p`)
- `[pcp2json.py:PCP2JSON.option]` — Callback handling parsed CLI options and arguments
- `[pcp2json.py:PCP2JSON.connect]` — Establishes PMAPI context and `pmfg` fetchgroup via `pmapi.pmContext.set_connect_options` and `pmapi.fetchgroup`
- `[pcp2json.py:PCP2JSON.validate_config]` — Validates configuration version, common options, and target metrics
- `[pcp2json.py:PCP2JSON.execute]` — Runs the main sampling and reporting loop with optional header output, check-only exit, daemonization, and clock alignment
- `[pcp2json.py:PCP2JSON.report]` — Formats sample timestamp and delegates to `write_json`
- `[pcp2json.py:PCP2JSON.write_header]` — Emits JSON comment header lines (`{ "//": ... }`) describing metric count, destination, and runtime
- `[pcp2json.py:PCP2JSON.write_json]` — Accumulates ranked metric sample values and metadata into `self.data['@pcp']['@hosts'][0]['@metrics']`
- `[pcp2json.py:PCP2JSON.finalize]` — Serializes accumulated `self.data` as JSON and writes to stdout/file or sends via HTTP POST

## Invariants

- `[pcp2json.py:PCP2JSON.__init__]` — Option precedence is strictly: (1) command line options, (2) configuration file options, (3) built-in defaults
- `[pcp2json.py:PCP2JSON.validate_config]` — Configuration version (`self.version`) must equal `CONFVER` (`1`) or the process writes an error to stderr and exits with code 1
- `[pcp2json.py:PCP2JSON.option]` — Output file path passed to `-F`/`--output-file` must not already exist (`os.path.exists(optarg)` triggers stderr message and `sys.exit(1)`)
- `[pcp2json.py:PCP2JSON.option]` — The `-4`/`--names-change` argument must be `ignore` (`0`), `abort` (`1`), or `update` (`2`), or the process exits with code 1
- `[pcp2json.py:PCP2JSON.validate_config]` — Enabling `self.everything` (`-X`) automatically forces `self.extended = 1` (`-x`), while `self.include_labels` (`-m`) remains independent
- `[pcp2json.py:PCP2JSON.execute]` — For non-archive contexts (`self.context.type != PM_CONTEXT_ARCHIVE`), `self.delay` and `self.interpol` are forced to `1`
- `[pcp2json.py:PCP2JSON.write_json]` — Output JSON nests all samples under `{'@pcp': {'@hosts': [{'@host': ..., '@source': ..., '@timezone': ..., '@metrics': [...]}]}}`, using `@`-prefixed keys for metadata, direct leaf objects for flat metrics (`inst == PM_IN_NULL`), and `{'@instances': [...]}` arrays for instance-domain metrics
- `[pcp2json.py:PCP2JSON.write_json]` — Floating-point values are formatted as strings using `format(value, '.<precision>f')` unless `self.exact_types` (`-E`) is set, in which case they are rounded via `round(value, precision)` and kept as numeric types

## Side Effects

- `[pcp2json.py:PCP2JSON.__init__]` — Reads config files from `DEFAULT_CONFIG`/CLI, parses CLI arguments, prepares metrics, and installs process signal handlers via `self.pmconfig.set_signal_handler()`
- `[pcp2json.py:PCP2JSON.connect]` — Opens PMAPI connection (to `pmcd`, local DSO PMDA, or archive) and calls `pmapi.c_api.pmSetContextOptions`
- `[pcp2json.py:PCP2JSON.execute]` — Daemonizes the process via `self.opts.daemonize()` when `--daemonize` is specified, and sleeps to align polling with host clock when `-A`/`--align` is set
- `[pcp2json.py:PCP2JSON.write_json]` — Opens `self.outfile` in write-text mode (`wt`) when `-F` is used and no URL is set
- `[pcp2json.py:PCP2JSON.finalize]` — Writes formatted JSON payload to stdout or `self.outfile` (ignoring `EPIPE`) and closes the writer, or performs an HTTP POST via `requests.post(self.url, ...)` with optional `HTTPBasicAuth`

## Verification

- Run: `cd qa && ./check`

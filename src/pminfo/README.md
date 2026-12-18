# pminfo

## Overview

Implements the `pminfo` command-line utility for querying and displaying PCP performance metric names, PMIDs, descriptors, values, event records, help text, labels, and SHA1 time-series identifiers from hosts, archives, or local contexts.

## Interface

- `[pminfo.c:main]` — CLI entry point for `pminfo`; supports flags `-a`/`--archive`, `-b`/`--batch`, `-c`/`--derived`, `-d`/`--desc`, `-D`/`--debug`, `-e`/`--metadata-errors`, `-F`/`--fetchall`, `-f`/`--fetch`, `-h`/`--host`, `-I`/`--fullindom`, `-K`/`--speclocal`, `-l`/`--labels`, `-L`/`--local-PMDA`, `-M`/`--fullpmid`, `-m`/`--pmid`, `-N`/`--uniqnames`, `-n`/`--namespace`, `-O`/`--origin`, `-r`/`--register`, `-s`/`--series`, `-t`/`--oneline`, `-T`/`--helptext`, `-v`/`--verify`, `-V`/`--version`, `-x`/`--events`, `-z`/`--hostzone`, `-Z`/`--timezone`, `-1`/`--desc-oneline`, `-?`/`--help`, and `@`/`--container`
- `[pminfo.c:myinstancehash]` — Computes a 20-byte SHA1 digest for an instance series JSON descriptor (`{"series":"instance","name":...,"labels":...}`)

## Invariants

- `[pminfo.c:main]` — In `PM_CONTEXT_ARCHIVE` mode, `batchsize` is forced to `1` and `pmSetMode(PM_MODE_FORW, &opts.origin, NULL)` is called before each fetch (`[pminfo.c:report]`) so every metric is sought from the archive origin
- `[pminfo.c:dometric]` — In `PM_CONTEXT_HOST` mode, accumulated `PDU_PMNS_NAMES` payload size (`pdusize`) is capped at 63 KiB (`63*1024` bytes), dynamically reducing `batchsize` to prevent exceeding `pmcd`'s 64 KiB PDU ceiling
- `[pminfo.c:main]` — Enabling verify mode (`-v` or `-e`) clears all display flags (`p_desc`, `p_mid`, `p_fullmid`, `p_help`, `p_oneline`, `p_value`, `p_force`, `p_label`) so only verification errors are reported
- `[pminfo.c:intrinsics]` — Series identifier hashes (`-s`) exclude labels marked with `PM_LABEL_OPTIONAL` when merging label sets (`[pminfo.c:mymetricseries]`)

## Side Effects

- `[pminfo.c:main]` — Loads global derived metric configurations via `pmLoadDerivedConfig` (`-c`), opens PMAPI contexts (host, archive, or local) via `pmNewContext`, trims namespace in archive mode via `pmTrimNameSpace`, and registers per-context derived metrics via `pmAddDerivedMetric` (`-r`)
- `[pminfo.c:report]` — Performs network or archive I/O via `pmLookupName`, `pmFetch`, `pmLookupDescs`/`pmLookupDesc`, `pmGetInDom`, `pmAddProfile`/`pmDelProfile`, `pmLookupText`/`pmLookupInDomText`, and `pmGet*Labels`, and writes formatted metric reports or verification diagnostics to `stdout`/`stderr`
- `[pminfo.c:myeventdump]` — Unpacks event and high-res event records via `pmUnpackEventRecords` / `pmUnpackHighResEventRecords` (which registers anonymous `event.flags` and `event.missed` metrics in the PMNS)

## Verification

- Run: `cd qa && ./check`

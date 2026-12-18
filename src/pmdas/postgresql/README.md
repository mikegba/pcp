# postgresql

## Overview

Intermediate blueprint grouping `src/pmdas/postgresql` subdirectories (audit_tools) within Performance Co-Pilot.

## Subdirectories & Boundaries

- `audit_tools`: [`./audit_tools/README.md`](./audit_tools/README.md) - Submodule `audit_tools` for the `postgresql` PMDA (`postgresql_audit_tables.sh`).

## Interface

- From `./audit_tools/`: `[postgresql_audit_tables.sh:postgresql_audit_tables]` — module script / definition

## Invariants

- None

## Side Effects

- None

## Verification

- Run: `cd qa && ./check`

# discover

## Overview

Kubernetes pod service-discovery helper script (`pcp-kube-pods.sh`) that queries pod IP addresses for `pmfind` and PCP service discovery.

## Interface

- `[pcp-kube-pods.sh:pcp-kube-pods]` — module script / definition

## Invariants

- `[pcp-kube-pods.sh:PCP_DIR]` — requires PCP environment configuration (`pcp.env`) to be sourced

## Side Effects

- None

## Verification

- Run: `cd qa && ./check`

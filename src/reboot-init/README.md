# reboot-init

## Overview

System boot initialization script (`reboot-init.sh`) that creates and sets permissions on temporary and transient PCP run directories (`/var/run/pcp`) after a system reboot.

## Interface

- `[reboot-init.sh:reboot-init]` — module script / definition

## Invariants

- `[reboot-init.sh:PCP_DIR]` — requires PCP environment configuration (`pcp.env`) to be sourced
- `[reboot-init.sh:id -u]` — verifies user/root execution privileges

## Side Effects

- `[reboot-init.sh:rm]` — creates, rotates, or removes filesystem logs/archives/configs

## Verification

- Run: `cd qa && ./check`

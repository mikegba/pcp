# sys

## Overview

Public C/C++ header definitions and platform abstractions under `src/include/pcp/mingw/sys` (`ioctl.h, mman.h, resource.h, select.h`).

## Interface

- `[ioctl.h:winsize]` — data structure / class definition
- `[ioctl.h:TIOCGWINSZ]` — macro / constant definition
- `[ioctl.h:ioctl]` — public declaration
- `[mman.h:MCL_CURRENT]` — macro / constant definition
- `[mman.h:MCL_FUTURE]` — macro / constant definition
- `[mman.h:mlockall]` — public declaration
- `[mman.h:munlockall]` — public declaration
- `[resource.h:rlimit]` — data structure / class definition
- `[resource.h:PRIO_PROCESS]` — macro / constant definition
- `[resource.h:PRIO_PGRP]` — macro / constant definition
- `[resource.h:PRIO_USER]` — macro / constant definition
- `[resource.h:RLIMIT_NOFILE]` — macro / constant definition
- `[resource.h:getpriority]` — public declaration
- `[resource.h:setpriority]` — public declaration
- `[resource.h:getrlimit]` — public declaration
- `[resource.h:setrlimit]` — public declaration
- `[wait.h:WNOHANG]` — macro / constant definition
- `[wait.h:WIFEXITED]` — macro / constant definition
- `[wait.h:WEXITSTATUS]` — macro / constant definition
- `[wait.h:WIFSIGNALED]` — macro / constant definition

## Invariants

- None

## Side Effects

- None

## Verification

- Run: `cd qa && ./check`

# mingw

## Overview

Public C/C++ header definitions and platform abstractions under `src/include/pcp/mingw` (`grp.h, htop_mingw.h, langinfo.h, pwd.h`).

## Interface

- `[grp.h:group]` — data structure / class definition
- `[grp.h:getgrgid]` — public declaration
- `[grp.h:getgrnam]` — public declaration
- `[grp.h:getgrent]` — public declaration
- `[grp.h:setgrent]` — public declaration
- `[grp.h:endgrent]` — public declaration
- `[htop_mingw.h:sigaction]` — data structure / class definition
- `[htop_mingw.h:itimerval]` — data structure / class definition
- `[htop_mingw.h:WCHAR]` — macro / constant definition
- `[htop_mingw.h:HAVE_PMTIMEVALTOTIMESPEC]` — macro / constant definition
- `[htop_mingw.h:HAVE_PMTIMESPECTOREAL]` — macro / constant definition
- `[htop_mingw.h:O_NONBLOCK]` — macro / constant definition
- `[htop_mingw.h:O_NOCTTY]` — macro / constant definition
- `[htop_mingw.h:O_NOFOLLOW]` — macro / constant definition
- `[htop_mingw.h:F_GETFL]` — macro / constant definition
- `[htop_mingw.h:F_SETFL]` — macro / constant definition
- `[htop_mingw.h:SIGHUP]` — macro / constant definition
- `[htop_mingw.h:SIGQUIT]` — macro / constant definition
- `[htop_mingw.h:sigemptyset]` — public declaration
- `[htop_mingw.h:sigfillset]` — public declaration
- `sys`: [`./sys/README.md`](./sys/README.md) - Public C/C++ header definitions and platform abstractions under `src/include/pcp/mingw/sys` (`ioctl.h, mman.h, resource.h, select.h`).

## Invariants

- `[htop_mingw.h:geteuid]` — process privilege / identity invariant

## Side Effects

- `[htop_mingw.h:mkdir]` — performs local filesystem or procfs/sysfs I/O
- `[htop_mingw.h:fork]` — spawns external child processes
- `[htop_mingw.h:signal]` — installs process signal handlers

## Verification

- Run: `cd qa && ./check`

# pmieconf

## Overview

Performance Co-Pilot daemon/client component (`pmieconf`) implemented in `rules.h, pmieconf.c, io.c, rate-syscalls.c`.

## Interface

- `[rules.h:atom_type]` — data structure / class definition
- `[rules.h:rule_t]` — typedef structure/enum
- `[rules.h:dep_t]` — typedef structure/enum
- `[rules.h:symbol_t]` — typedef structure/enum
- `[rules.h:DEFAULT_RULES]` — macro / constant definition
- `[rules.h:DEFAULT_ROOT_PMIE]` — macro / constant definition
- `[rules.h:DEFAULT_CONFIG]` — macro / constant definition
- `[rules.h:DEFAULT_USER_PMIE]` — macro / constant definition
- `[rules.h:TYPE_STRING]` — macro / constant definition
- `[rules.h:TYPE_DOUBLE]` — macro / constant definition
- `[rules.h:initialise]` — public declaration
- `[rules.h:get_pmiefile]` — public declaration
- `[rules.h:get_rules]` — public declaration
- `[pmieconf.c:print_help]` — public function
- `[pmieconf.c:print_attribute]` — public function
- `[pmieconf.c:print_rule_summary]` — public function
- `[pmieconf.c:print_rule]` — public function
- `[pmieconf.c:write_pmie]` — public function
- `[pmieconf.c:main]` — CLI entry point
- `[pmieconf.c:longopts]` — `pmLongOptions` descriptor table

## Invariants

- `[pmieconf.c:pmgetopt_r]` — CLI option validation invariant
- `[rules.c:getuid]` — process privilege / identity invariant

## Side Effects

- `[pmieconf.c:system]` — spawns external child processes
- `[io.c:__pmSetSignalHandler]` — installs process signal handlers
- `[rate-syscalls.c:socket]` — performs network / IPC socket I/O
- `[rate-syscalls.c:open]` — performs local filesystem or procfs/sysfs I/O
- `[rate-syscalls.c:system]` — spawns external child processes
- `[rules.c:write]` — performs local filesystem or procfs/sysfs I/O
- `[rules.c:signal]` — installs process signal handlers

## Verification

- Run: `cd qa && ./check`

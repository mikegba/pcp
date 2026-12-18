BPF modules here.

# `vmlinux.h`

`vmlinux.h` contains architecture specific type information from the
kernel.  Ideally it is generated during the build, in order to catch
any compilation errors beforehand (e.g. rename of a struct member in
the kernel).  When the `vmlinux.h` doesn't match the kernel types,
and the eBPF program performs a problematic operation (e.g. accessing
a renamed struct member) the eBPF verifier will block the program at
runtime.

However, some build environments don't have BTF enabled or are running
with old kernels, therefore we're vendoring `vmlinux.h` files generated
on different architectures from the iovisor/bcc project.

If `--with-pmdabpf` is to be enabled via the `./configure` script, an
architecture-specific `vmlinux.h` must be present for the platform in
the vendored libbpf-tools directory.

If missing upstream, this header will need to be regenerated and sent
to the iovisor/bcc project.  In order to do this, we run the following:

```
$ bpftool btf dump file /sys/kernel/btf/vmlinux format c > vmlinux.h
```

This generates a complete vmlinux.h, which is 2-3MB in size.

The only use of bpftool in the PCP build is for src/pmdas/bpf/modules
skeleton code generation.

<!-- EGM_BLUEPRINT_START -->
## Overview

Submodule `modules` for the `bpf` PMDA (`common.h, module.h, netatop.h, bashreadline.c`).

## Interface

- `[common.h:__KERNEL__]` — macro / constant definition
- `[common.h:KERNEL_VERSION]` — macro / constant definition
- `[common.h:BPF_ANY]` — macro / constant definition
- `[common.h:add_or_create_entry]` — public declaration
- `[module.h:module]` — typedef structure/enum
- `[module.h:int]` — public declaration
- `[module.h:void]` — public declaration
- `[module.h:fill_instids_log2]` — public declaration
- `[module.h:fill_instids]` — public declaration
- `[module.h:this]` — `pmdaIndom` descriptor table
- `[module.h:slots]` — `pmdaMetric` descriptor table
- `[module.h:and]` — `pmdaMetric` descriptor table
- `[module.h:records]` — `pmdaIndom` descriptor table
- `[netatop.h:taskcount]` — data structure / class definition
- `[netatop.h:__NETATOP__]` — macro / constant definition
- `[netatop.h:bpf_attach]` — public declaration
- `[netatop.h:bpf_destroy]` — public declaration
- `[netatop.h:cleanup]` — public declaration
- `[bashreadline.c:tailq_entry]` — data structure / class definition
- `[biolatency.bpf.c:trace_rq_start]` — public function

## Invariants

- `[bashreadline.c:PM_ERR_INST]` — PCP error boundary check
- `[biolatency.c:PM_ERR_INST]` — PCP error boundary check
- `[biosnoop.c:PM_ERR_INST]` — PCP error boundary check
- `[execsnoop.c:PM_ERR_INST]` — PCP error boundary check
- `[exitsnoop.c:PM_ERR_INST]` — PCP error boundary check
- `[fsslower.c:PM_ERR_INST]` — PCP error boundary check
- `[mountsnoop.c:PM_ERR_INST]` — PCP error boundary check
- `[oomkill.c:PM_ERR_INST]` — PCP error boundary check
- `[opensnoop.c:assert]` — runtime assertion invariant
- `[opensnoop.c:PM_ERR_INST]` — PCP error boundary check

## Side Effects

- `[module.h:execsnoop]` — spawns external child processes
- `[bashreadline.c:open]` — performs local filesystem or procfs/sysfs I/O
- `[bashreadline.c:popen]` — spawns external child processes
- `[biolatency.c:open]` — performs local filesystem or procfs/sysfs I/O
- `[biosnoop.c:open]` — performs local filesystem or procfs/sysfs I/O
- `[execsnoop.c:open]` — performs local filesystem or procfs/sysfs I/O
- `[execsnoop.c:execsnoop]` — spawns external child processes
- `[exitsnoop.c:open]` — performs local filesystem or procfs/sysfs I/O
- `[exitsnoop.c:signal]` — installs process signal handlers
- `[fsslower.c:open]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`
<!-- EGM_BLUEPRINT_END -->

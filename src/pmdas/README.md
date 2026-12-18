# pmdas

## Overview

Intermediate blueprint grouping `src/pmdas` subdirectories (aix, amdgpu, apache, bash, bpf, bpftrace, btrfs, cifs, and 55 more) within Performance Co-Pilot.

## Subdirectories & Boundaries

- `aix`: [`./aix/README.md`](./aix/README.md) - Performance Metrics Domain Agent (PMDA) for `aix`, collecting and exporting `aix` subsystem metrics to `pmcd` (`common.h, aix.c, cpu.c, cpu_total.c`).
- `amdgpu`: [`./amdgpu/README.md`](./amdgpu/README.md) - Performance Metrics Domain Agent (PMDA) for `amdgpu`, collecting and exporting `amdgpu` subsystem metrics to `pmcd` (`drm.h, amdgpu.c, drm.c, fake.c`).
- `apache`: [`./apache/README.md`](./apache/README.md) - Performance Metrics Domain Agent (PMDA) for `apache`, collecting and exporting `apache` subsystem metrics to `pmcd` (`apache.c`).
- `bash`: [`./bash/README.md`](./bash/README.md) - Performance Metrics Domain Agent (PMDA) for `bash`, collecting and exporting `bash` subsystem metrics to `pmcd` (`event.h, bash.c, bashproc.sh, event.c`).
- `bpf`: [`./bpf/README.md`](./bpf/README.md) - Performance Metrics Domain Agent (PMDA) for `bpf`, collecting and exporting `bpf` subsystem metrics to `pmcd` (`bpf.h, zmalloc.h, bpf.c`).
- `bpftrace`: [`./bpftrace/README.md`](./bpftrace/README.md) - Performance Metrics Domain Agent (PMDA) for `bpftrace`, collecting and exporting `bpftrace` subsystem metrics to `pmcd` (`__init__.py`).
- `btrfs`: [`./btrfs/README.md`](./btrfs/README.md) - Performance Metrics Domain Agent (PMDA) for `btrfs`, collecting and exporting `btrfs` subsystem metrics to `pmcd` (`btrfs_dev.h, btrfs_fs.h, btrfs_utils.h, clusters.h`).
- `cifs`: [`./cifs/README.md`](./cifs/README.md) - Performance Metrics Domain Agent (PMDA) for `cifs`, collecting and exporting `cifs` subsystem metrics to `pmcd` (`pmdacifs.h, stats.h, pmda.c, stats.c`).
- `cisco`: [`./cisco/README.md`](./cisco/README.md) - Performance Metrics Domain Agent (PMDA) for `cisco`, collecting and exporting `cisco` subsystem metrics to `pmcd` (`cisco.h, cisco.c, interface.c, parse.sh`).
- `darwin`: [`./darwin/README.md`](./darwin/README.md) - Performance Metrics Domain Agent (PMDA) for `darwin`, collecting and exporting `darwin` subsystem metrics to `pmcd` (`apfs.h, cpu.h, cpuload.h, darwin.h`).
- `darwin_proc`: [`./darwin_proc/README.md`](./darwin_proc/README.md) - Performance Metrics Domain Agent (PMDA) for `darwin_proc`, collecting and exporting `darwin_proc` subsystem metrics to `pmcd` (`contexts.h, kinfo_proc.h, contexts.c, kinfo_proc.c`).
- `db2local`: [`./db2local/README.md`](./db2local/README.md) - Performance Metrics Domain Agent (PMDA) for `db2local`, collecting and exporting `db2local` subsystem metrics to `pmcd` (`check-config.py`).
- `denki`: [`./denki/README.md`](./denki/README.md) - Performance Metrics Domain Agent (PMDA) for `denki`, collecting and exporting `denki` subsystem metrics to `pmcd` (`denki.c`).
- `dm`: [`./dm/README.md`](./dm/README.md) - Performance Metrics Domain Agent (PMDA) for `dm`, collecting and exporting `dm` subsystem metrics to `pmcd` (`dmcache.h, dmcrypt.h, dmmultipath.h, dmstats.h`).
- `docker`: [`./docker/README.md`](./docker/README.md) - Performance Metrics Domain Agent (PMDA) for `docker`, collecting and exporting `docker` subsystem metrics to `pmcd` (`docker.c`).
- `etw`: [`./etw/README.md`](./etw/README.md) - Performance Metrics Domain Agent (PMDA) for `etw`, collecting and exporting `etw` subsystem metrics to `pmcd` (`event.h, ring_buffer.h, util.h, event.c`).
- `farm`: [`./farm/README.md`](./farm/README.md) - Performance Metrics Domain Agent (PMDA) for `farm`, collecting and exporting `farm` subsystem metrics to `pmcd` (`farm_stats.h, pmdafarm.h, farm_stats.c, pmda.c`).
- `freebsd`: [`./freebsd/README.md`](./freebsd/README.md) - Performance Metrics Domain Agent (PMDA) for `freebsd`, collecting and exporting `freebsd` subsystem metrics to `pmcd` (`freebsd.h, freebsd.c, disk.c, netif.c`).
- `gfs2`: [`./gfs2/README.md`](./gfs2/README.md) - Performance Metrics Domain Agent (PMDA) for `gfs2`, collecting and exporting `gfs2` subsystem metrics to `pmcd` (`control.h, ftrace.h, glockfd.h, glocks.h`).
- `hacluster`: [`./hacluster/README.md`](./hacluster/README.md) - Performance Metrics Domain Agent (PMDA) for `hacluster`, collecting and exporting `hacluster` subsystem metrics to `pmcd` (`corosync.h, drbd.h, pacemaker.h, pmdahacluster.h`).
- `infiniband`: [`./infiniband/README.md`](./infiniband/README.md) - Performance Metrics Domain Agent (PMDA) for `infiniband`, collecting and exporting `infiniband` subsystem metrics to `pmcd` (`ibpmda.h, ib.c, pmda.c`).
- `jbd2`: [`./jbd2/README.md`](./jbd2/README.md) - Performance Metrics Domain Agent (PMDA) for `jbd2`, collecting and exporting `jbd2` subsystem metrics to `pmcd` (`convert.h, proc_jbd2.h, pmda.c, proc_jbd2.c`).
- `kvm`: [`./kvm/README.md`](./kvm/README.md) - Performance Metrics Domain Agent (PMDA) for `kvm`, collecting and exporting `kvm` subsystem metrics to `pmcd` (`kvmstat.h, kvmstat.c`).
- `linux`: [`./linux/README.md`](./linux/README.md) - Performance Metrics Domain Agent (PMDA) for `linux`, collecting and exporting `linux` subsystem metrics to `pmcd` (`convert.h, cpu_topology.h, filesys.h, getinfo.h`).
- `linux_proc`: [`./linux_proc/README.md`](./linux_proc/README.md) - Performance Metrics Domain Agent (PMDA) for `linux_proc`, collecting and exporting `linux_proc` subsystem metrics to `pmcd` (`acct.h, cgroups.h, clusters.h, config.h`).
- `linux_sockets`: [`./linux_sockets/README.md`](./linux_sockets/README.md) - Performance Metrics Domain Agent (PMDA) for `linux_sockets`, collecting and exporting `linux_sockets` subsystem metrics to `pmcd` (`cluster.h, indom.h, ss_stats.h, metrictab.c`).
- `linux_xfs`: [`./linux_xfs/README.md`](./linux_xfs/README.md) - Performance Metrics Domain Agent (PMDA) for `linux_xfs`, collecting and exporting `linux_xfs` subsystem metrics to `pmcd` (`clusters.h, filesys.h, indom.h, sysfs_xfs.h`).
- `linux_zfs`: [`./linux_zfs/README.md`](./linux_zfs/README.md) - Performance Metrics Domain Agent (PMDA) for `linux_zfs`, collecting and exporting `linux_zfs` subsystem metrics to `pmcd` (`clusters.h, zfs_abdstats.h, zfs_arcstats.h, zfs_dbufstats.h`).
- `logger`: [`./logger/README.md`](./logger/README.md) - Performance Metrics Domain Agent (PMDA) for `logger`, collecting and exporting `logger` subsystem metrics to `pmcd` (`event.h, util.h, logger.c, event.c`).
- `lustrecomm`: [`./lustrecomm/README.md`](./lustrecomm/README.md) - Performance Metrics Domain Agent (PMDA) for `lustrecomm`, collecting and exporting `lustrecomm` subsystem metrics to `pmcd` (`libreadfiles.h, lustrecomm.c, file_indexed.c, file_single.c`).
- `mailq`: [`./mailq/README.md`](./mailq/README.md) - Performance Metrics Domain Agent (PMDA) for `mailq`, collecting and exporting `mailq` subsystem metrics to `pmcd` (`mailq.c`).
- `mmv`: [`./mmv/README.md`](./mmv/README.md) - Performance Metrics Domain Agent (PMDA) for `mmv`, collecting and exporting `mmv` subsystem metrics to `pmcd` (`acme.c, mmvdump.c`).
- `mounts`: [`./mounts/README.md`](./mounts/README.md) - Performance Metrics Domain Agent (PMDA) for `mounts`, collecting and exporting `mounts` subsystem metrics to `pmcd` (`mounts.c`).
- `netbsd`: [`./netbsd/README.md`](./netbsd/README.md) - Performance Metrics Domain Agent (PMDA) for `netbsd`, collecting and exporting `netbsd` subsystem metrics to `pmcd` (`netbsd.h, netbsd.c, disk.c, filesys.c`).
- `nvidia`: [`./nvidia/README.md`](./nvidia/README.md) - Performance Metrics Domain Agent (PMDA) for `nvidia`, collecting and exporting `nvidia` subsystem metrics to `pmcd` (`localnvml.h, nvidia.c, localnvml.c`).
- `openbsd`: [`./openbsd/README.md`](./openbsd/README.md) - Performance Metrics Domain Agent (PMDA) for `openbsd`, collecting and exporting `openbsd` subsystem metrics to `pmcd` (`openbsd.h, openbsd.c, disk.c, filesys.c`).
- `overhead`: [`./overhead/README.md`](./overhead/README.md) - Performance Metrics Domain Agent (PMDA) for `overhead`, collecting and exporting `overhead` subsystem metrics to `pmcd` (`overhead.h, overhead.c, config.c, pmda.c`).
- `perfevent`: [`./perfevent/README.md`](./perfevent/README.md) - Performance Metrics Domain Agent (PMDA) for `perfevent`, collecting and exporting `perfevent` subsystem metrics to `pmcd` (`architecture.h, configparser.h, parse_events.h, perfinterface.h`).
- `pipe`: [`./pipe/README.md`](./pipe/README.md) - Performance Metrics Domain Agent (PMDA) for `pipe`, collecting and exporting `pipe` subsystem metrics to `pmcd` (`event.h, util.h, pipe.c, event.c`).
- `pmcd`: [`./pmcd/README.md`](./pmcd/README.md) - Intermediate blueprint grouping `src/pmdas/pmcd` subdirectories (src) within Performance Co-Pilot.
- `pmimport`: [`./pmimport/README.md`](./pmimport/README.md) - Performance Metrics Domain Agent (PMDA) for `pmimport`, collecting and exporting `pmimport` subsystem metrics to `pmcd` (`pmda_pmimport.c`).
- `podman`: [`./podman/README.md`](./podman/README.md) - Performance Metrics Domain Agent (PMDA) for `podman`, collecting and exporting `podman` subsystem metrics to `pmcd` (`podman.h, podman.c, pmda.c`).
- `postgresql`: [`./postgresql/README.md`](./postgresql/README.md) - Intermediate blueprint grouping `src/pmdas/postgresql` subdirectories (audit_tools) within Performance Co-Pilot.
- `process`: [`./process/README.md`](./process/README.md) - Performance Metrics Domain Agent (PMDA) for `process`, collecting and exporting `process` subsystem metrics to `pmcd` (`process.c`).
- `resctrl`: [`./resctrl/README.md`](./resctrl/README.md) - Performance Metrics Domain Agent (PMDA) for `resctrl`, collecting and exporting `resctrl` subsystem metrics to `pmcd` (`resctrl.c`).
- `root`: [`./root/README.md`](./root/README.md) - Performance Metrics Domain Agent (PMDA) for `root`, collecting and exporting `root` subsystem metrics to `pmcd` (`docker.h, lxc.h, podman.h, root.h`).
- `sample`: [`./sample/README.md`](./sample/README.md) - Performance Metrics Domain Agent (PMDA) for `sample`, collecting and exporting `sample` subsystem metrics to `pmcd` (`domain.h`).
- `sendmail`: [`./sendmail/README.md`](./sendmail/README.md) - Performance Metrics Domain Agent (PMDA) for `sendmail`, collecting and exporting `sendmail` subsystem metrics to `pmcd` (`sendmail.c`).
- `shping`: [`./shping/README.md`](./shping/README.md) - Performance Metrics Domain Agent (PMDA) for `shping`, collecting and exporting `shping` subsystem metrics to `pmcd` (`shping.h, shping.c, pmda.c`).
- `simple`: [`./simple/README.md`](./simple/README.md) - Performance Metrics Domain Agent (PMDA) for `simple`, collecting and exporting `simple` subsystem metrics to `pmcd` (`simple.c`).
- `smart`: [`./smart/README.md`](./smart/README.md) - Performance Metrics Domain Agent (PMDA) for `smart`, collecting and exporting `smart` subsystem metrics to `pmcd` (`pmdasmart.h, smart_stats.h, pmda.c, smart_stats.c`).
- `solaris`: [`./solaris/README.md`](./solaris/README.md) - Performance Metrics Domain Agent (PMDA) for `solaris`, collecting and exporting `solaris` subsystem metrics to `pmcd` (`clusters.h, common.h, netmib2.h, solaris.c`).
- `statsd`: [`./statsd/README.md`](./statsd/README.md) - Intermediate blueprint grouping `src/pmdas/statsd` subdirectories (src) within Performance Co-Pilot.
- `summary`: [`./summary/README.md`](./summary/README.md) - Performance Metrics Domain Agent (PMDA) for `summary`, collecting and exporting `summary` subsystem metrics to `pmcd` (`summary.h, summary.c, mainloop.c, pmda.c`).
- `systemd`: [`./systemd/README.md`](./systemd/README.md) - Performance Metrics Domain Agent (PMDA) for `systemd`, collecting and exporting `systemd` subsystem metrics to `pmcd` (`systemd.c`).
- `trace`: [`./trace/README.md`](./trace/README.md) - Performance Metrics Domain Agent (PMDA) for `trace`, collecting and exporting `trace` subsystem metrics to `pmcd` (`Makefile.proto, app1.c, app2.c, app3.c`).
- `trivial`: [`./trivial/README.md`](./trivial/README.md) - Performance Metrics Domain Agent (PMDA) for `trivial`, collecting and exporting `trivial` subsystem metrics to `pmcd` (`trivial.c`).
- `txmon`: [`./txmon/README.md`](./txmon/README.md) - Performance Metrics Domain Agent (PMDA) for `txmon`, collecting and exporting `txmon` subsystem metrics to `pmcd` (`txmon.h, txmon.c, txrecord.c`).
- `valkey`: [`./valkey/README.md`](./valkey/README.md) - Performance Metrics Domain Agent (PMDA) for `valkey`, collecting and exporting `valkey` subsystem metrics to `pmcd` (`pmdavalkey.c`).
- `weblog`: [`./weblog/README.md`](./weblog/README.md) - Performance Metrics Domain Agent (PMDA) for `weblog`, collecting and exporting `weblog` subsystem metrics to `pmcd` (`weblog.h, weblog.c, check_match.c, pmda.c`).
- `windows`: [`./windows/README.md`](./windows/README.md) - Performance Metrics Domain Agent (PMDA) for `windows`, collecting and exporting `windows` subsystem metrics to `pmcd` (`hal_mock.h, hypnotoad.h, indom_registry.h, nonblocking_guard.h`).
- `windows_sockets`: [`./windows_sockets/README.md`](./windows_sockets/README.md) - Performance Metrics Domain Agent (PMDA) for `windows_sockets`, collecting and exporting `windows_sockets` subsystem metrics to `pmcd` (`cluster.h, indom.h, ss_stats.h, metrictab.c`).
- `zimbra`: [`./zimbra/README.md`](./zimbra/README.md) - Performance Metrics Domain Agent (PMDA) for `zimbra`, collecting and exporting `zimbra` subsystem metrics to `pmcd` (`runaszimbra.c, zimbraprobe.sh`).

## Interface

- From `./aix/`: `[common.h:method_t]` — typedef structure/enum
- From `./aix/`: `[common.h:metricdesc_t]` — typedef structure/enum
- From `./aix/`: `[common.h:M_CPU_TOTAL]` — macro / constant definition
- From `./amdgpu/`: `[drm.h:drmReturn_t]` — typedef structure/enum
- From `./amdgpu/`: `[drm.h:drmMemory_t]` — typedef structure/enum
- From `./amdgpu/`: `[drm.h:DRMShutdown]` — public declaration
- From `./apache/`: `[apache.c:apache_init]` — public function
- From `./apache/`: `[apache.c:main]` — CLI entry point
- From `./apache/`: `[apache.c:longopts]` — `pmLongOptions` descriptor table
- From `./bash/`: `[event.h:bash_process_t]` — typedef structure/enum
- From `./bash/`: `[event.h:bash_trace_t]` — typedef structure/enum
- From `./bash/`: `[event.h:MINIMUM_VERSION]` — macro / constant definition
- From `./bpf/`: `[bpf.h:sdsHashCallBack]` — public declaration
- From `./bpf/`: `[bpf.h:sdsCompareCallBack]` — public declaration
- From `./bpf/`: `[bpf.h:sdsDupCallBack]` — public declaration
- From `./bpftrace/`: `[__init__.py:__init__]` — module script / definition
- From `./btrfs/`: `[btrfs_dev.h:btrfs_dev_t]` — typedef structure/enum
- From `./btrfs/`: `[btrfs_dev.h:btrfs_dev_refresh]` — public declaration

## Invariants

- From `./aix/`: `[aix.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant
- From `./amdgpu/`: `[amdgpu.c:PM_ERR_INST]` — PCP error boundary check
- From `./amdgpu/`: `[amdgpu.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant
- From `./apache/`: `[apache.c:PM_ERR_AGAIN]` — PCP error boundary check
- From `./apache/`: `[apache.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant
- From `./bash/`: `[bash.c:PM_ERR_PMID]` — PCP error boundary check
- From `./bash/`: `[bash.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant
- From `./bpf/`: `[bpf.c:pmdaInterface]` — PMDA domain and interface version negotiation invariant
- From `./btrfs/`: `[btrfs_dev.c:PM_ERR_INST]` — PCP error boundary check
- From `./btrfs/`: `[btrfs_fs.c:PM_ERR_INST]` — PCP error boundary check

## Side Effects

- From `./aix/`: `[common.h:write]` — performs local filesystem or procfs/sysfs I/O
- From `./aix/`: `[aix.c:pmdaDSO]` — registers PMDA with PMCD and processes metric fetch/instance PDUs
- From `./amdgpu/`: `[amdgpu.c:pmdaDSO]` — registers PMDA with PMCD and processes metric fetch/instance PDUs
- From `./amdgpu/`: `[drm.c:open]` — performs local filesystem or procfs/sysfs I/O
- From `./apache/`: `[apache.c:pmdaDaemon]` — registers PMDA with PMCD and processes metric fetch/instance PDUs
- From `./bash/`: `[bash.c:pmdaDaemon]` — registers PMDA with PMCD and processes metric fetch/instance PDUs
- From `./bash/`: `[bash.c:signal]` — installs process signal handlers
- From `./bpf/`: `[bpf.c:pmdaDSO]` — registers PMDA with PMCD and processes metric fetch/instance PDUs
- From `./btrfs/`: `[btrfs_dev.c:fopen]` — performs local filesystem or procfs/sysfs I/O
- From `./btrfs/`: `[btrfs_fs.c:fopen]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`

/*
 * Windows Native Dual-Privilege Telemetry Engine
 * (Win32 / NT Kernel / IP Helper / PSAPI / Power / SCM / EventLog / GUI)
 *
 * Provides:
 * 1. Automatic privilege detection & SeDebugPrivilege / SeProfileSingleProcessPrivilege
 *    enablement when running elevated or as LocalSystem.
 * 2. Unprivileged native fallbacks for CPU, Memory, Kernel Pools, Filesystems,
 *    Network Interfaces, TCPv4/TCPv6, and UDPv4/UDPv6 when PDH is restricted.
 * 3. Linux parity metrics (load average, runnable, intr, dpc, drops, avail, mountdir).
 * 4. Deep Windows-native observability (Timer resolution, Executive Objects,
 *    Per-Core Power/Frequency/Throttling, SCM Services, EventLog, GUI handles).
 *
 * Copyright (c) 2026 Performance Co-Pilot.  All Rights Reserved.
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 */

#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <psapi.h>
#include <iphlpapi.h>
#include <powrprof.h>
#include <math.h>
#undef ANY_SIZE
#include "hypnotoad.h"
#include "indom_registry.h"
#include "nonblocking_guard.h"
#include "hal_mock.h"

static pcp_service_guard_t scm_guard;

char *windows_privilege_mode = "standard_user";
unsigned int windows_is_elevated = 0;
unsigned int windows_ncpu_Fallback = 1;

static int saved_domain = 79;

/* NT API structures for unprivileged CPU / DPC / Interrupt & Timer telemetry */
typedef struct _WIN_PROC_PERF_INFO {
    LARGE_INTEGER IdleTime;
    LARGE_INTEGER KernelTime;
    LARGE_INTEGER UserTime;
    LARGE_INTEGER DpcTime;
    LARGE_INTEGER InterruptTime;
    ULONG InterruptCount;
} WIN_PROC_PERF_INFO;

#define SystemProcessorPerformanceInformation 8
typedef LONG (NTAPI *pfnNtQuerySystemInformation)(ULONG, PVOID, ULONG, PULONG);
typedef LONG (NTAPI *pfnNtQueryTimerResolution)(PULONG, PULONG, PULONG);
typedef LONG (WINAPI *pfnCallNtPowerInformation)(INT, PVOID, ULONG, PVOID, ULONG);

typedef struct _WIN_PROC_POWER_INFO {
    ULONG Number;
    ULONG MaxMhz;
    ULONG CurrentMhz;
    ULONG MhzLimit;
    ULONG MaxIdleState;
    ULONG CurrentIdleState;
} WIN_PROC_POWER_INFO;

static pfnNtQuerySystemInformation fnNtQuerySystemInformation;
static pfnNtQueryTimerResolution fnNtQueryTimerResolution;
static pfnCallNtPowerInformation fnCallNtPowerInformation;

static WIN_PROC_PERF_INFO cpu_perf[MAX_WIN_CPUS];
static WIN_PROC_POWER_INFO cpu_power[MAX_WIN_CPUS];
static unsigned int cpu_count_queried;
static int have_cpu_perf;
static int have_cpu_power;

int
windows_get_core_mhz(unsigned int core_id, unsigned long *cur_mhz, unsigned long *max_mhz)
{
    if (!have_cpu_power || core_id >= windows_ncpu_Fallback || core_id >= MAX_WIN_CPUS)
	return 0;
    if (cur_mhz)
	*cur_mhz = cpu_power[core_id].CurrentMhz;
    if (max_mhz)
	*max_mhz = cpu_power[core_id].MaxMhz;
    return 1;
}

static PERFORMANCE_INFORMATION win_perf_info;
static int have_perf_info;

/* Load average tracking (1, 5, 15 min) */
static float win_loadavg[3] = { 0.0f, 0.0f, 0.0f };
static ULONGLONG last_load_tick;
static ULONGLONG prev_total_busy_100ns;
static ULONGLONG prev_total_all_100ns;

/* Timer resolution (100ns units) */
static __uint32_t timer_min_100ns;
static __uint32_t timer_max_100ns;
static __uint32_t timer_cur_100ns;

/* Network interface native table cache */
typedef struct {
    char name[128];
    int inst;
    __uint64_t in_bytes;
    __uint64_t out_bytes;
    __uint64_t in_pkts;
    __uint64_t out_pkts;
    __uint64_t in_errs;
    __uint64_t out_errs;
    __uint64_t in_drops;
    __uint64_t out_drops;
    __uint64_t speed_bps;
    __uint32_t mtu;
    __uint32_t up;
} win_netif_t;

#define MAX_WIN_NETIFS 64
static win_netif_t netif_tab[MAX_WIN_NETIFS];
static int netif_count;

/* TCPv4 / TCPv6 / UDPv4 / UDPv6 MIB statistics */
static MIB_TCPSTATS tcp4_stats;
static MIB_TCPSTATS tcp6_stats;
static MIB_UDPSTATS udp4_stats;
static MIB_UDPSTATS udp6_stats;
static int have_tcp4_stats, have_tcp6_stats, have_udp4_stats, have_udp6_stats;

/* Windows Services (SCM) cache */
typedef struct {
    char name[128];
    int inst;
    __uint32_t state;
    char state_str[24];
    __uint32_t pid;
    __uint32_t flags;
} win_service_t;

static win_service_t *service_tab;
static int service_count;
static int service_alloc;
static __uint32_t svc_running_total;
static __uint32_t svc_stopped_total;
static __uint32_t svc_pending_total;

/* EventLog record counters */
static __uint64_t evt_system_records;
static __uint64_t evt_application_records;
static __uint64_t evt_security_records;

/* GUI object counts */
static __uint32_t gui_gdi_total;
static __uint32_t gui_user_total;

/*
 * Windows PSI (Pressure Stall Information) Engine
 * Tracks 10s, 60s, 300s EWMA stall percentages and monotonic usec stall totals
 * for cpu.some, memory.some, memory.full, io.some, io.full, and irq.full,
 * plus CreateMemoryResourceNotification kernel watermark states.
 */
typedef struct {
    float avg[3];       /* [0]=10 second, [1]=1 minute, [2]=5 minute (0..100%) */
    __uint64_t total;   /* cumulative stall time in microseconds */
} win_psi_t;

static win_psi_t psi_cpu_some;
static win_psi_t psi_mem_some;
static win_psi_t psi_mem_full;
static win_psi_t psi_io_some;
static win_psi_t psi_io_full;
static win_psi_t psi_irq_full;

static HANDLE hLowMemResource;
static HANDLE hHighMemResource;
static __uint32_t win_low_mem_notified;
static __uint32_t win_high_mem_notified;

static PDH_HQUERY psi_pdh_query;
static PDH_HCOUNTER psi_ctr_runq;
static PDH_HCOUNTER psi_ctr_page_reads;
static PDH_HCOUNTER psi_ctr_standby_repurp;
static PDH_HCOUNTER psi_ctr_disk_idle;
static PDH_HCOUNTER psi_ctr_disk_qlen;

static ULONGLONG last_psi_tick;
static ULONGLONG prev_psi_busy_100ns;
static ULONGLONG prev_psi_all_100ns;
static ULONGLONG prev_psi_irq_100ns;
static ULONGLONG prev_psi_page_reads;
static ULONGLONG prev_psi_standby_repurp;
static ULONGLONG prev_psi_disk_idle_100ns;
static ULONGLONG prev_psi_disk_base_100ns;

static void
enable_token_privilege(HANDLE hToken, const char *privName)
{
    TOKEN_PRIVILEGES tp;
    LUID luid;

    if (!LookupPrivilegeValueA(NULL, privName, &luid))
	return;
    tp.PrivilegeCount = 1;
    tp.Privileges[0].Luid = luid;
    tp.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;
    AdjustTokenPrivileges(hToken, FALSE, &tp, sizeof(tp), NULL, NULL);
}

static void
detect_privileges_and_enable_tokens(void)
{
    HANDLE hToken = NULL;
    TOKEN_ELEVATION elev;
    DWORD retLen = 0;
    PDH_HQUERY q = NULL;
    PDH_HCOUNTER c = NULL;

    if (OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY | TOKEN_ADJUST_PRIVILEGES, &hToken) ||
	OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &hToken)) {
	if (GetTokenInformation(hToken, TokenElevation, &elev, sizeof(elev), &retLen)) {
	    if (elev.TokenIsElevated)
		windows_is_elevated = 1;
	}
	if (windows_is_elevated) {
	    enable_token_privilege(hToken, SE_DEBUG_NAME);
	    enable_token_privilege(hToken, SE_PROF_SINGLE_PROCESS_NAME);
	}
	CloseHandle(hToken);
    }

    if (windows_is_elevated) {
	windows_privilege_mode = "elevated";
    } else if (PdhOpenQueryA(NULL, 0, &q) == ERROR_SUCCESS) {
	if (PdhAddCounterA(q, "\\Processor(_Total)\\% Processor Time", 0, &c) == ERROR_SUCCESS)
	    windows_privilege_mode = "perfmon_user";
	else
	    windows_privilege_mode = "standard_user";
	PdhCloseQuery(q);
    }
}

pdh_metric_t *
windows_find_metric(unsigned int cluster, unsigned int item)
{
    int i;

    if (cluster == 0 && item < (unsigned int)metricdesc_sz &&
	pmID_cluster(metricdesc[item].desc.pmid) == 0 &&
	pmID_item(metricdesc[item].desc.pmid) == item) {
	return &metricdesc[item];
    }
    for (i = 0; i < metricdesc_sz; i++) {
	if (pmID_cluster(metricdesc[i].desc.pmid) == cluster &&
	    pmID_item(metricdesc[i].desc.pmid) == item)
	    return &metricdesc[i];
    }
    return NULL;
}

static void
refresh_cpu_and_power(int domain)
{
    pmInDom cpu_indom = INDOM(domain, CPU_INDOM);
    pmInDom load_indom = INDOM(domain, LOADAV_INDOM);
    ULONG retLen = 0;
    unsigned int i, ncpus;
    static void *seen = (void *)0xfeedbabe;

    ncpus = GetActiveProcessorCount(ALL_PROCESSOR_GROUPS);
    if (ncpus == 0) {
	SYSTEM_INFO si;
	GetSystemInfo(&si);
	ncpus = si.dwNumberOfProcessors > 0 ? si.dwNumberOfProcessors : 1;
    }
    if (ncpus > MAX_WIN_CPUS)
	ncpus = MAX_WIN_CPUS;
    windows_ncpu_Fallback = ncpus;

    for (i = 0; i < ncpus; i++) {
	char cname[16];
	pmsprintf(cname, sizeof(cname), "cpu%u", i);
	pmdaCacheStore(cpu_indom, PMDA_CACHE_ADD, cname, seen);
    }
    windows_indom_setup[CPU_INDOM] = 1;

    pmdaCacheStore(load_indom, PMDA_CACHE_ADD, "1 minute", seen);
    pmdaCacheStore(load_indom, PMDA_CACHE_ADD, "5 minute", seen);
    pmdaCacheStore(load_indom, PMDA_CACHE_ADD, "15 minute", seen);
    windows_indom_setup[LOADAV_INDOM] = 1;

    have_cpu_perf = 0;
    if (fnNtQuerySystemInformation != NULL) {
	memset(cpu_perf, 0, sizeof(cpu_perf));
	if (fnNtQuerySystemInformation(SystemProcessorPerformanceInformation,
		cpu_perf, sizeof(WIN_PROC_PERF_INFO) * ncpus, &retLen) == 0) {
	    cpu_count_queried = retLen / sizeof(WIN_PROC_PERF_INFO);
	    if (cpu_count_queried > 0)
		have_cpu_perf = 1;
	}
    }

    have_cpu_power = 0;
    if (fnCallNtPowerInformation != NULL) {
	memset(cpu_power, 0, sizeof(cpu_power));
	if (fnCallNtPowerInformation(ProcessorInformation, NULL, 0,
		cpu_power, sizeof(WIN_PROC_POWER_INFO) * ncpus) == 0) {
	    have_cpu_power = 1;
	}
    }

    if (have_cpu_perf) {
	ULONGLONG now_tick = GetTickCount64();
	ULONGLONG total_busy = 0, total_all = 0;
	for (i = 0; i < cpu_count_queried; i++) {
	    ULONGLONG idle = (ULONGLONG)cpu_perf[i].IdleTime.QuadPart;
	    ULONGLONG kern = (ULONGLONG)cpu_perf[i].KernelTime.QuadPart;
	    ULONGLONG user = (ULONGLONG)cpu_perf[i].UserTime.QuadPart;
	    ULONGLONG sys = (kern > idle) ? (kern - idle) : 0;
	    total_busy += (user + sys);
	    total_all += (user + kern);
	}
	if (last_load_tick == 0) {
	    double busy_cores = (total_all > 0)
		? ((double)total_busy / (double)total_all) * (double)cpu_count_queried
		: 0.0;
	    win_loadavg[0] = win_loadavg[1] = win_loadavg[2] = (float)busy_cores;
	} else if (now_tick > last_load_tick && total_all > prev_total_all_100ns) {
	    double dt_sec = (double)(now_tick - last_load_tick) / 1000.0;
	    double d_busy = (double)(total_busy - prev_total_busy_100ns);
	    double d_all = (double)(total_all - prev_total_all_100ns);
	    double inst_load = (d_all > 0.0) ? ((d_busy / d_all) * (double)cpu_count_queried) : 0.0;
	    pdh_metric_t *qmp = windows_find_metric(CLUSTER_PARITY, 1);
	    if (qmp && qmp->num_vals > 0 && (qmp->vals[0].flags & V_COLLECTED))
		inst_load += (double)qmp->vals[0].atom.ul;
	    double a1 = exp(-dt_sec / 60.0);
	    double a5 = exp(-dt_sec / 300.0);
	    double a15 = exp(-dt_sec / 900.0);
	    win_loadavg[0] = (float)(win_loadavg[0] * a1 + inst_load * (1.0 - a1));
	    win_loadavg[1] = (float)(win_loadavg[1] * a5 + inst_load * (1.0 - a5));
	    win_loadavg[2] = (float)(win_loadavg[2] * a15 + inst_load * (1.0 - a15));
	}
	last_load_tick = now_tick;
	prev_total_busy_100ns = total_busy;
	prev_total_all_100ns = total_all;
    }

    if (fnNtQueryTimerResolution != NULL) {
	ULONG tmin = 0, tmax = 0, tcur = 0;
	if (fnNtQueryTimerResolution(&tmax, &tmin, &tcur) == 0) {
	    timer_min_100ns = (__uint32_t)tmin;
	    timer_max_100ns = (__uint32_t)tmax;
	    timer_cur_100ns = (__uint32_t)tcur;
	}
    }
}

static void
refresh_filesys_indom_native(int domain)
{
    pmInDom fs_indom = INDOM(domain, FILESYS_INDOM);
    char drives[256] = {0};
    DWORD len = GetLogicalDriveStringsA(sizeof(drives) - 1, drives);
    char *p;
    static void *seen = (void *)0xfeedbabe;

    if (len == 0)
	return;
    for (p = drives; *p; p += strlen(p) + 1) {
	UINT dtype = GetDriveTypeA(p);
	if (dtype == DRIVE_FIXED || dtype == DRIVE_RAMDISK) {
	    char dname[8];
	    pmstrncpy(dname, sizeof(dname), p);
	    if (strlen(dname) >= 2 && dname[1] == ':')
		dname[2] = '\0';
	    pmdaCacheStore(fs_indom, PMDA_CACHE_ADD, dname, seen);
	}
    }
    windows_indom_setup[FILESYS_INDOM] = 1;
}

static void
refresh_netif_and_tcp_udp(int domain)
{
    pmInDom netif_indom = INDOM(domain, NETIF_INDOM);
    PMIB_IF_TABLE2 pIfTable = NULL;
    static void *seen = (void *)0xfeedbabe;
    ULONG i;

    netif_count = 0;
    if (GetIfTable2(&pIfTable) == NO_ERROR && pIfTable != NULL) {
	for (i = 0; i < pIfTable->NumEntries && netif_count < MAX_WIN_NETIFS; i++) {
	    MIB_IF_ROW2 *row = &pIfTable->Table[i];
	    char desc[128] = {0};
	    char *p;
	    int inst = -1, dup_idx = -1, k;

	    if (row->InterfaceAndOperStatusFlags.FilterInterface)
		continue;
	    if (!row->InterfaceAndOperStatusFlags.HardwareInterface &&
		row->Type != IF_TYPE_SOFTWARE_LOOPBACK)
		continue;

	    WideCharToMultiByte(CP_UTF8, 0, row->Description, -1, desc, sizeof(desc) - 1, NULL, NULL);
	    if (desc[0] == '\0')
		WideCharToMultiByte(CP_UTF8, 0, row->Alias, -1, desc, sizeof(desc) - 1, NULL, NULL);
	    if (desc[0] == '\0')
		continue;
	    if (strstr(desc, " -") != NULL ||
		strncmp(desc, "WAN Miniport", 12) == 0 ||
		strstr(desc, "Virtual Adapter") != NULL ||
		strstr(desc, "Kernel Debug") != NULL)
		continue;

	    for (p = desc; *p; p++) {
		if (*p == '(') *p = '[';
		else if (*p == ')') *p = ']';
		else if (*p == '#' || *p == '/' || *p == '\\' || *p == ' ') *p = '_';
	    }

	    for (k = 0; k < netif_count; k++) {
		if (strcmp(netif_tab[k].name, desc) == 0) {
		    dup_idx = k;
		    break;
		}
	    }
	    if (dup_idx >= 0)
		continue;

	    inst = pmdaCacheStore(netif_indom, PMDA_CACHE_ADD, desc, seen);
	    if (inst < 0)
		continue;

	    win_netif_t *nif = &netif_tab[netif_count++];
	    pmstrncpy(nif->name, sizeof(nif->name), desc);
	    nif->inst = inst;
	    nif->in_bytes = row->InOctets;
	    nif->out_bytes = row->OutOctets;
	    nif->in_pkts = row->InUcastPkts + row->InNUcastPkts;
	    nif->out_pkts = row->OutUcastPkts + row->OutNUcastPkts;
	    nif->in_errs = row->InErrors;
	    nif->out_errs = row->OutErrors;
	    nif->in_drops = row->InDiscards;
	    nif->out_drops = row->OutDiscards;
	    nif->speed_bps = (row->TransmitLinkSpeed != ~(ULONG64)0) ? row->TransmitLinkSpeed : 0;
	    nif->mtu = row->Mtu;
	    nif->up = (row->OperStatus == IfOperStatusUp) ? 1 : 0;
	}
	FreeMibTable(pIfTable);
	windows_indom_setup[NETIF_INDOM] = 1;
    }

    have_tcp4_stats = (GetTcpStatisticsEx(&tcp4_stats, AF_INET) == NO_ERROR);
    have_tcp6_stats = (GetTcpStatisticsEx(&tcp6_stats, AF_INET6) == NO_ERROR);
    have_udp4_stats = (GetUdpStatisticsEx(&udp4_stats, AF_INET) == NO_ERROR);
    have_udp6_stats = (GetUdpStatisticsEx(&udp6_stats, AF_INET6) == NO_ERROR);
}

static const char *
scm_state_to_str(DWORD state)
{
    switch (state) {
    case SERVICE_STOPPED:          return "STOPPED";
    case SERVICE_START_PENDING:    return "START_PENDING";
    case SERVICE_STOP_PENDING:     return "STOP_PENDING";
    case SERVICE_RUNNING:          return "RUNNING";
    case SERVICE_CONTINUE_PENDING: return "CONTINUE_PENDING";
    case SERVICE_PAUSE_PENDING:    return "PAUSE_PENDING";
    case SERVICE_PAUSED:           return "PAUSED";
    default:                       return "UNKNOWN";
    }
}

int
windows_is_service_running(const char *svc_name)
{
    int i;
    if (!svc_name || svc_name[0] == '\0')
	return 0;
    for (i = 0; i < service_count; i++) {
	if (strcasecmp(service_tab[i].name, svc_name) == 0)
	    return (service_tab[i].state == SERVICE_RUNNING) ? 1 : 0;
    }
    return 0;
}

static void
refresh_services_scm(int domain)
{
    pmInDom svc_indom = INDOM(domain, SERVICE_INDOM);
    SC_HANDLE hSCM;
    DWORD bytesNeeded = 0, numServices = 0, resumeHandle = 0;
    LPBYTE buf = NULL;
    DWORD i;
    uint64_t t_start, t_elapsed;
    static void *seen = (void *)0xfeedbabe;

    if (!pcp_service_guard_check_tick(&scm_guard, GetTickCount64()))
	return;

    t_start = GetTickCount64();
    service_count = 0;
    svc_running_total = 0;
    svc_stopped_total = 0;
    svc_pending_total = 0;

    hSCM = OpenSCManagerA(NULL, NULL, SC_MANAGER_ENUMERATE_SERVICE);
    if (hSCM == NULL) {
	pcp_service_guard_record_duration_tick(&scm_guard, scm_guard.timeout_threshold_ms + 1U, GetTickCount64());
	return;
    }

    EnumServicesStatusExA(hSCM, SC_ENUM_PROCESS_INFO, SERVICE_WIN32,
			  SERVICE_STATE_ALL, NULL, 0, &bytesNeeded,
			  &numServices, &resumeHandle, NULL);
    if (bytesNeeded == 0) {
	CloseServiceHandle(hSCM);
	return;
    }

    buf = (LPBYTE)malloc(bytesNeeded + 256);
    if (buf == NULL) {
	CloseServiceHandle(hSCM);
	return;
    }

    resumeHandle = 0;
    if (EnumServicesStatusExA(hSCM, SC_ENUM_PROCESS_INFO, SERVICE_WIN32,
			      SERVICE_STATE_ALL, buf, bytesNeeded + 256,
			      &bytesNeeded, &numServices, &resumeHandle, NULL)) {
	LPENUM_SERVICE_STATUS_PROCESSA entries = (LPENUM_SERVICE_STATUS_PROCESSA)buf;
	pmdaCacheOp(svc_indom, PMDA_CACHE_INACTIVE);

	if ((int)numServices > service_alloc) {
	    win_service_t *tmp = (win_service_t *)realloc(service_tab, numServices * sizeof(win_service_t));
	    if (tmp != NULL) {
		service_tab = tmp;
		service_alloc = (int)numServices;
	    }
	}

	for (i = 0; i < numServices && (int)i < service_alloc; i++) {
	    char sname[128];
	    char *p;
	    int inst;

	    pmstrncpy(sname, sizeof(sname), entries[i].lpServiceName);
	    for (p = sname; *p; p++) {
		if (*p == ' ')
		    *p = '_';
	    }
	    inst = pmdaCacheStore(svc_indom, PMDA_CACHE_ADD, sname, seen);
	    if (inst < 0)
		continue;

	    win_service_t *sv = &service_tab[service_count++];
	    pmstrncpy(sv->name, sizeof(sv->name), sname);
	    sv->inst = inst;
	    sv->state = (__uint32_t)entries[i].ServiceStatusProcess.dwCurrentState;
	    pmstrncpy(sv->state_str, sizeof(sv->state_str),
		      scm_state_to_str(entries[i].ServiceStatusProcess.dwCurrentState));
	    sv->pid = (__uint32_t)entries[i].ServiceStatusProcess.dwProcessId;
	    sv->flags = (__uint32_t)entries[i].ServiceStatusProcess.dwServiceFlags;

	    if (sv->state == SERVICE_RUNNING)
		svc_running_total++;
	    else if (sv->state == SERVICE_STOPPED)
		svc_stopped_total++;
	    else
		svc_pending_total++;
	}
	windows_indom_setup[SERVICE_INDOM] = 1;
    }

    free(buf);
    CloseServiceHandle(hSCM);
    t_elapsed = GetTickCount64() - t_start;
    pcp_service_guard_record_duration_tick(&scm_guard, (uint32_t)t_elapsed, GetTickCount64());
}

static __uint64_t
query_eventlog_count(const char *channel)
{
    HANDLE hLog = OpenEventLogA(NULL, channel);
    DWORD count = 0, oldest = 0;
    __uint64_t total = 0;

    if (hLog != NULL) {
	if (GetNumberOfEventLogRecords(hLog, &count)) {
	    if (GetOldestEventLogRecord(hLog, &oldest) && oldest > 1)
		total = (__uint64_t)oldest + (__uint64_t)count - 1ULL;
	    else
		total = (__uint64_t)count;
	}
	CloseEventLog(hLog);
    }
    return total;
}

static void
refresh_subsys_eventlog_and_gui(void)
{
    evt_system_records = query_eventlog_count("System");
    evt_application_records = query_eventlog_count("Application");
    evt_security_records = query_eventlog_count("Security");

    gui_gdi_total = (__uint32_t)GetGuiResources(GetCurrentProcess(), GR_GDIOBJECTS);
    gui_user_total = (__uint32_t)GetGuiResources(GetCurrentProcess(), GR_USEROBJECTS);
}

static void
update_ewma3(float avg[3], double sample_pct, double dt_sec)
{
    double a10 = exp(-dt_sec / 10.0);
    double a60 = exp(-dt_sec / 60.0);
    double a300 = exp(-dt_sec / 300.0);

    if (sample_pct < 0.0) sample_pct = 0.0;
    if (sample_pct > 100.0) sample_pct = 100.0;

    avg[0] = (float)(avg[0] * a10 + sample_pct * (1.0 - a10));
    avg[1] = (float)(avg[1] * a60 + sample_pct * (1.0 - a60));
    avg[2] = (float)(avg[2] * a300 + sample_pct * (1.0 - a300));
}

static void
refresh_pressure_psi(int domain)
{
    pmInDom pressure_indom = INDOM(domain, PRESSURE_INDOM);
    static void *seen = (void *)0xfeedbabe;
    ULONGLONG now_tick = GetTickCount64();
    ULONGLONG total_busy_100ns = 0, total_all_100ns = 0, total_irq_100ns = 0;
    ULONGLONG cur_runq = 0, cur_page_reads = 0, cur_standby_repurp = 0;
    ULONGLONG cur_disk_idle_100ns = 0, cur_disk_base_100ns = 0, cur_disk_qlen = 0;
    unsigned int i, ncpus = (cpu_count_queried > 0) ? cpu_count_queried : windows_ncpu_Fallback;
    BOOL bState = FALSE;

    if (ncpus == 0)
	ncpus = 1;

    pmdaCacheStore(pressure_indom, PMDA_CACHE_ADD, "10 second", seen);
    pmdaCacheStore(pressure_indom, PMDA_CACHE_ADD, "1 minute", seen);
    pmdaCacheStore(pressure_indom, PMDA_CACHE_ADD, "5 minute", seen);
    windows_indom_setup[PRESSURE_INDOM] = 1;

    if (hLowMemResource != NULL && QueryMemoryResourceNotification(hLowMemResource, &bState))
	win_low_mem_notified = bState ? 1 : 0;
    if (hHighMemResource != NULL && QueryMemoryResourceNotification(hHighMemResource, &bState))
	win_high_mem_notified = bState ? 1 : 0;

    if (psi_pdh_query != NULL && PdhCollectQueryData(psi_pdh_query) == ERROR_SUCCESS) {
	PDH_RAW_COUNTER raw;
	if (psi_ctr_runq && PdhGetRawCounterValue(psi_ctr_runq, NULL, &raw) == ERROR_SUCCESS)
	    cur_runq = (ULONGLONG)raw.FirstValue;
	if (psi_ctr_page_reads && PdhGetRawCounterValue(psi_ctr_page_reads, NULL, &raw) == ERROR_SUCCESS)
	    cur_page_reads = (ULONGLONG)raw.FirstValue;
	if (psi_ctr_standby_repurp && PdhGetRawCounterValue(psi_ctr_standby_repurp, NULL, &raw) == ERROR_SUCCESS)
	    cur_standby_repurp = (ULONGLONG)raw.FirstValue;
	if (psi_ctr_disk_idle && PdhGetRawCounterValue(psi_ctr_disk_idle, NULL, &raw) == ERROR_SUCCESS) {
	    cur_disk_idle_100ns = (ULONGLONG)raw.FirstValue;
	    cur_disk_base_100ns = (ULONGLONG)raw.SecondValue;
	}
	if (psi_ctr_disk_qlen && PdhGetRawCounterValue(psi_ctr_disk_qlen, NULL, &raw) == ERROR_SUCCESS)
	    cur_disk_qlen = (ULONGLONG)raw.FirstValue;
    }

    if (have_cpu_perf) {
	for (i = 0; i < cpu_count_queried; i++) {
	    ULONGLONG idle = (ULONGLONG)cpu_perf[i].IdleTime.QuadPart;
	    ULONGLONG kern = (ULONGLONG)cpu_perf[i].KernelTime.QuadPart;
	    ULONGLONG user = (ULONGLONG)cpu_perf[i].UserTime.QuadPart;
	    ULONGLONG intr = (ULONGLONG)cpu_perf[i].InterruptTime.QuadPart;
	    ULONGLONG dpc  = (ULONGLONG)cpu_perf[i].DpcTime.QuadPart;
	    ULONGLONG sys  = (kern > idle) ? (kern - idle) : 0;
	    total_busy_100ns += (user + sys);
	    total_all_100ns  += (user + kern);
	    total_irq_100ns  += (intr + dpc);
	}
    }

    /* Direct monotonic total for irq.full (host-normalized usec) */
    if (total_irq_100ns > 0)
	psi_irq_full.total = (total_irq_100ns / 10ULL) / (__uint64_t)ncpus;

    if (last_psi_tick == 0) {
	double irq_frac = (total_all_100ns > 0)
	    ? ((double)total_irq_100ns / (double)total_all_100ns) : 0.0;
	double busy_frac = (total_all_100ns > 0)
	    ? ((double)total_busy_100ns / (double)total_all_100ns) : 0.0;
	double runq_frac = (cur_runq > 0)
	    ? ((double)cur_runq / (double)(cur_runq + ncpus)) : 0.0;
	double cpu_some_pct = 100.0 * (runq_frac + irq_frac * busy_frac);
	double irq_full_pct = 100.0 * irq_frac;
	double io_some_pct  = (cur_disk_qlen > 0)
	    ? (100.0 * (double)cur_disk_qlen / (double)(cur_disk_qlen + 1)) : 0.0;
	double io_full_pct  = io_some_pct * (1.0 - busy_frac);
	double mem_some_pct = win_low_mem_notified ? 25.0 : 0.0;
	double mem_full_pct = mem_some_pct / (double)ncpus;
	ULONGLONG uptime_usec = now_tick * 1000ULL;

	if (cpu_some_pct > 100.0) cpu_some_pct = 100.0;
	psi_cpu_some.avg[0] = psi_cpu_some.avg[1] = psi_cpu_some.avg[2] = (float)cpu_some_pct;
	psi_irq_full.avg[0] = psi_irq_full.avg[1] = psi_irq_full.avg[2] = (float)irq_full_pct;
	psi_io_some.avg[0]  = psi_io_some.avg[1]  = psi_io_some.avg[2]  = (float)io_some_pct;
	psi_io_full.avg[0]  = psi_io_full.avg[1]  = psi_io_full.avg[2]  = (float)io_full_pct;
	psi_mem_some.avg[0] = psi_mem_some.avg[1] = psi_mem_some.avg[2] = (float)mem_some_pct;
	psi_mem_full.avg[0] = psi_mem_full.avg[1] = psi_mem_full.avg[2] = (float)mem_full_pct;

	/* Seed cumulative stall totals from boot counters */
	psi_cpu_some.total = (__uint64_t)((double)psi_irq_full.total * busy_frac);
	psi_mem_some.total = cur_page_reads * 400ULL + cur_standby_repurp * 50ULL;
	psi_mem_full.total = psi_mem_some.total / (__uint64_t)ncpus;
	if (cur_disk_base_100ns > cur_disk_idle_100ns && cur_disk_idle_100ns > 0) {
	    ULONGLONG busy_disk_usec = (cur_disk_base_100ns - cur_disk_idle_100ns) / 10ULL;
	    if (busy_disk_usec > uptime_usec)
		busy_disk_usec = uptime_usec / 20ULL;
	    psi_io_some.total = busy_disk_usec;
	} else {
	    psi_io_some.total = uptime_usec / 100ULL;
	}
	psi_io_full.total = (__uint64_t)((double)psi_io_some.total * (1.0 - busy_frac));
    } else if (now_tick > last_psi_tick) {
	double dt_sec = (double)(now_tick - last_psi_tick) / 1000.0;
	double dt_usec = dt_sec * 1000000.0;
	double d_busy = (total_busy_100ns >= prev_psi_busy_100ns)
	    ? (double)(total_busy_100ns - prev_psi_busy_100ns) : 0.0;
	double d_all  = (total_all_100ns > prev_psi_all_100ns)
	    ? (double)(total_all_100ns - prev_psi_all_100ns) : (dt_sec * 10000000.0 * ncpus);
	double d_irq  = (total_irq_100ns >= prev_psi_irq_100ns)
	    ? (double)(total_irq_100ns - prev_psi_irq_100ns) : 0.0;
	double busy_frac = (d_all > 0.0) ? (d_busy / d_all) : 0.0;
	double irq_frac  = (d_all > 0.0) ? (d_irq / d_all) : 0.0;
	double runq_frac = (cur_runq > 0) ? ((double)cur_runq / (double)(cur_runq + ncpus)) : 0.0;
	double cpu_some_frac = runq_frac + irq_frac * busy_frac;
	double mem_some_frac = 0.0, mem_full_frac = 0.0;
	double io_some_frac = 0.0, io_full_frac = 0.0;

	if (busy_frac > 1.0) busy_frac = 1.0;
	if (irq_frac > 1.0) irq_frac = 1.0;
	if (cpu_some_frac > 1.0) cpu_some_frac = 1.0;

	/* Memory stall fraction from hard page-ins + standby refaults + low-memory notification */
	{
	    ULONGLONG d_pgreads = (cur_page_reads >= prev_psi_page_reads)
		? (cur_page_reads - prev_psi_page_reads) : 0;
	    ULONGLONG d_repurp  = (cur_standby_repurp >= prev_psi_standby_repurp)
		? (cur_standby_repurp - prev_psi_standby_repurp) : 0;
	    double stall_usec = (double)d_pgreads * 1500.0 + (double)d_repurp * 50.0;
	    mem_some_frac = (dt_usec > 0.0) ? (stall_usec / dt_usec) : 0.0;
	    if (win_low_mem_notified)
		mem_some_frac += 0.25;
	    if (mem_some_frac > 1.0) mem_some_frac = 1.0;
	    mem_full_frac = mem_some_frac / (double)ncpus;
	}

	/* I/O stall fraction from disk idle complement + queue backlog */
	if (cur_disk_base_100ns > prev_psi_disk_base_100ns &&
	    cur_disk_idle_100ns >= prev_psi_disk_idle_100ns) {
	    double d_idle = (double)(cur_disk_idle_100ns - prev_psi_disk_idle_100ns);
	    double d_base = (double)(cur_disk_base_100ns - prev_psi_disk_base_100ns);
	    double idle_ratio = (d_base > 0.0) ? (d_idle / d_base) : 1.0;
	    if (idle_ratio < 0.0) idle_ratio = 0.0;
	    if (idle_ratio > 1.0) idle_ratio = 1.0;
	    io_some_frac = 1.0 - idle_ratio;
	} else if (cur_disk_qlen > 0) {
	    io_some_frac = (double)cur_disk_qlen / (double)(cur_disk_qlen + 1);
	}
	if (io_some_frac > 1.0) io_some_frac = 1.0;
	io_full_frac = io_some_frac * (1.0 - busy_frac);

	/* Advance monotonic microsecond stall counters */
	psi_cpu_some.total += (__uint64_t)(dt_usec * cpu_some_frac);
	psi_mem_some.total += (__uint64_t)(dt_usec * mem_some_frac);
	psi_mem_full.total += (__uint64_t)(dt_usec * mem_full_frac);
	psi_io_some.total  += (__uint64_t)(dt_usec * io_some_frac);
	psi_io_full.total  += (__uint64_t)(dt_usec * io_full_frac);

	/* Update 10s, 1m, 5m EWMA percentages */
	update_ewma3(psi_cpu_some.avg, cpu_some_frac * 100.0, dt_sec);
	update_ewma3(psi_mem_some.avg, mem_some_frac * 100.0, dt_sec);
	update_ewma3(psi_mem_full.avg, mem_full_frac * 100.0, dt_sec);
	update_ewma3(psi_io_some.avg,  io_some_frac * 100.0,  dt_sec);
	update_ewma3(psi_io_full.avg,  io_full_frac * 100.0,  dt_sec);
	update_ewma3(psi_irq_full.avg, irq_frac * 100.0,      dt_sec);
    }

    last_psi_tick = now_tick;
    prev_psi_busy_100ns = total_busy_100ns;
    prev_psi_all_100ns = total_all_100ns;
    prev_psi_irq_100ns = total_irq_100ns;
    prev_psi_page_reads = cur_page_reads;
    prev_psi_standby_repurp = cur_standby_repurp;
    prev_psi_disk_idle_100ns = cur_disk_idle_100ns;
    prev_psi_disk_base_100ns = cur_disk_base_100ns;
}

void
windows_native_init(int domain)
{
    HMODULE hNtdll, hPowr;

    saved_domain = domain;
    pcp_service_guard_init(&scm_guard, 250);
    hal_init(NULL);
    detect_privileges_and_enable_tokens();

    hNtdll = GetModuleHandleW(L"ntdll.dll");
    if (hNtdll != NULL) {
	fnNtQuerySystemInformation = (pfnNtQuerySystemInformation)
	    GetProcAddress(hNtdll, "NtQuerySystemInformation");
	fnNtQueryTimerResolution = (pfnNtQueryTimerResolution)
	    GetProcAddress(hNtdll, "NtQueryTimerResolution");
    }

    hPowr = LoadLibraryA("powrprof.dll");
    if (hPowr != NULL) {
	fnCallNtPowerInformation = (pfnCallNtPowerInformation)
	    GetProcAddress(hPowr, "CallNtPowerInformation");
    }

    hLowMemResource = CreateMemoryResourceNotification(LowMemoryResourceNotification);
    hHighMemResource = CreateMemoryResourceNotification(HighMemoryResourceNotification);

    if (PdhOpenQueryA(NULL, 0, &psi_pdh_query) == ERROR_SUCCESS) {
	PdhAddCounterA(psi_pdh_query, "\\System\\Processor Queue Length", 0, &psi_ctr_runq);
	PdhAddCounterA(psi_pdh_query, "\\Memory\\Page Reads/sec", 0, &psi_ctr_page_reads);
	PdhAddCounterA(psi_pdh_query, "\\Memory\\Transition Pages Repurposed/sec", 0, &psi_ctr_standby_repurp);
	PdhAddCounterA(psi_pdh_query, "\\PhysicalDisk(_Total)\\% Idle Time", 0, &psi_ctr_disk_idle);
	PdhAddCounterA(psi_pdh_query, "\\PhysicalDisk(_Total)\\Current Disk Queue Length", 0, &psi_ctr_disk_qlen);
    }

    refresh_cpu_and_power(domain);
    refresh_filesys_indom_native(domain);
    refresh_netif_and_tcp_udp(domain);
    refresh_pressure_psi(domain);
    windows_storage_init(domain);
    windows_hardware_init(domain);
    windows_hyperv_init(domain);
    windows_workloads_init(domain);
}

void
windows_native_refresh_indom(int serial, pmInDom indom)
{
    int domain = pmInDom_domain(indom);
    switch (serial) {
    case CPU_INDOM:
    case LOADAV_INDOM:
	refresh_cpu_and_power(domain);
	break;
    case FILESYS_INDOM:
	refresh_filesys_indom_native(domain);
	break;
    case NETIF_INDOM:
	refresh_netif_and_tcp_udp(domain);
	break;
    case SERVICE_INDOM:
	refresh_services_scm(domain);
	break;
    case PRESSURE_INDOM:
	refresh_pressure_psi(domain);
	break;
    case MINIFILTER_INDOM:
    case S2D_POOL_INDOM:
    case NVME_INDOM:
	windows_storage_refresh_indom(serial, indom);
	break;
    case HW_SOCKET_INDOM:
    case HW_GPU_INDOM:
    case HW_FAN_INDOM:
    case HW_VOLTAGE_INDOM:
	windows_hardware_refresh_indom(serial, indom);
	break;
    case HV_VM_INDOM:
    case HV_VSWITCH_INDOM:
    case HV_CONTAINER_INDOM:
	windows_hyperv_refresh_indom(serial, indom);
	break;
    case IIS_POOL_INDOM:
    case SQL_INST_INDOM:
	windows_workloads_refresh_indom(serial, indom);
	break;
    default:
	break;
    }
}

void
windows_native_fetch_refresh(int domain, int need_mem, int need_parity,
			     int need_win_kernel, int need_win_service, int need_win_subsys)
{
    if (need_mem || need_win_kernel) {
	memset(&win_perf_info, 0, sizeof(win_perf_info));
	win_perf_info.cb = sizeof(win_perf_info);
	have_perf_info = GetPerformanceInfo(&win_perf_info, sizeof(win_perf_info)) ? 1 : 0;
    }
    if (need_parity || need_win_kernel) {
	refresh_cpu_and_power(domain);
    }
    if (need_parity) {
	refresh_netif_and_tcp_udp(domain);
    }
    if (need_win_service) {
	refresh_services_scm(domain);
    }
    if (need_win_subsys) {
	refresh_subsys_eventlog_and_gui();
    }
    if (need_parity || need_win_kernel) {
	refresh_pressure_psi(domain);
    }
}

static int
resolve_filesys_rootpath(pmInDom fs_indom, unsigned int inst, char *rootpath, size_t rootpath_sz)
{
    char *name = NULL;
    void *sp = NULL;

    if (pmdaCacheLookup(fs_indom, inst, &name, &sp) != PMDA_CACHE_ACTIVE || name == NULL)
	return 0;

    if (strlen(name) == 2 && name[1] == ':')
	pmsprintf(rootpath, rootpath_sz, "%s\\", name);
    else
	pmstrncpy(rootpath, rootpath_sz, name);
    return 1;
}

int
windows_filesys_native(unsigned int domain, unsigned int item, unsigned int inst, pmAtomValue *atom)
{
    pmInDom fs_indom = INDOM(domain, FILESYS_INDOM);
    char rootpath[16] = {0};
    ULARGE_INTEGER freeCaller, totalBytes, totalFree;

    if (!resolve_filesys_rootpath(fs_indom, inst, rootpath, sizeof(rootpath)))
	return 0;

    if (!GetDiskFreeSpaceExA(rootpath, &freeCaller, &totalBytes, &totalFree) || totalBytes.QuadPart == 0)
	return 0;

    switch (item) {
    case 67: /* filesys.full */
	atom->f = (float)(100.0 * (double)(totalBytes.QuadPart - totalFree.QuadPart) / (double)totalBytes.QuadPart);
	return 1;
    case 117: /* filesys.capacity (KB) */
	atom->ull = totalBytes.QuadPart / 1024ULL;
	return 1;
    case 118: /* filesys.used (KB) */
	atom->ull = (totalBytes.QuadPart - totalFree.QuadPart) / 1024ULL;
	return 1;
    case 119: /* filesys.free (KB) */
	atom->ull = totalFree.QuadPart / 1024ULL;
	return 1;
    }
    return 0;
}

static win_netif_t *
lookup_native_netif(unsigned int inst)
{
    int i;
    for (i = 0; i < netif_count; i++) {
	if ((unsigned int)netif_tab[i].inst == inst)
	    return &netif_tab[i];
    }
    return NULL;
}

int
windows_native_fallback_cluster0(unsigned int domain, unsigned int item, unsigned int inst, pmAtomValue *atom)
{
    unsigned int i;

    switch (item) {
    case 0: /* kernel.all.cpu.user */
    case 1: /* kernel.all.cpu.idle */
    case 2: /* kernel.all.cpu.sys */
    case 3: /* kernel.all.cpu.intr */
	if (!have_cpu_perf)
	    return 0;
	{
	    ULONGLONG sum = 0;
	    for (i = 0; i < cpu_count_queried; i++) {
		ULONGLONG idle = (ULONGLONG)cpu_perf[i].IdleTime.QuadPart;
		ULONGLONG kern = (ULONGLONG)cpu_perf[i].KernelTime.QuadPart;
		ULONGLONG user = (ULONGLONG)cpu_perf[i].UserTime.QuadPart;
		ULONGLONG intr = (ULONGLONG)cpu_perf[i].InterruptTime.QuadPart;
		if (item == 0) sum += user;
		else if (item == 1) sum += idle;
		else if (item == 2) sum += (kern > idle) ? (kern - idle) : 0;
		else if (item == 3) sum += intr;
	    }
	    atom->ull = sum / 10ULL; /* 100ns -> usec */
	    return 1;
	}
    case 4: /* kernel.percpu.cpu.user */
    case 5: /* kernel.percpu.cpu.idle */
    case 6: /* kernel.percpu.cpu.sys */
    case 7: /* kernel.percpu.cpu.intr */
	if (!have_cpu_perf || inst >= cpu_count_queried)
	    return 0;
	{
	    ULONGLONG idle = (ULONGLONG)cpu_perf[inst].IdleTime.QuadPart;
	    ULONGLONG kern = (ULONGLONG)cpu_perf[inst].KernelTime.QuadPart;
	    ULONGLONG user = (ULONGLONG)cpu_perf[inst].UserTime.QuadPart;
	    ULONGLONG intr = (ULONGLONG)cpu_perf[inst].InterruptTime.QuadPart;
	    if (item == 4) atom->ull = user / 10ULL;
	    else if (item == 5) atom->ull = idle / 10ULL;
	    else if (item == 6) atom->ull = ((kern > idle) ? (kern - idle) : 0) / 10ULL;
	    else if (item == 7) atom->ull = intr / 10ULL;
	    return 1;
	}
    case 8: /* kernel.num_processes */
    case 173: /* process.count */
	if (!have_perf_info) return 0;
	atom->ul = (__uint32_t)win_perf_info.ProcessCount;
	return 1;
    case 9: /* kernel.num_threads */
	if (!have_perf_info) return 0;
	atom->ul = (__uint32_t)win_perf_info.ThreadCount;
	return 1;
    case 28: /* mem.available (MBytes) */
	if (windows_memstat.ullAvailPhys > 0) {
	    atom->ull = windows_memstat.ullAvailPhys / (1024ULL * 1024ULL);
	    return 1;
	}
	return 0;
    case 29: /* mem.committed_bytes */
	if (!have_perf_info) return 0;
	atom->ull = (__uint64_t)win_perf_info.CommitTotal * (__uint64_t)win_perf_info.PageSize;
	return 1;
    case 30: /* mem.pool.paged_bytes */
	if (!have_perf_info) return 0;
	atom->ull = (__uint64_t)win_perf_info.KernelPaged * (__uint64_t)win_perf_info.PageSize;
	return 1;
    case 31: /* mem.pool.non_paged_bytes */
	if (!have_perf_info) return 0;
	atom->ull = (__uint64_t)win_perf_info.KernelNonpaged * (__uint64_t)win_perf_info.PageSize;
	return 1;
    case 136: /* mem.commit_limit */
	if (!have_perf_info) return 0;
	atom->ll = (__int64_t)win_perf_info.CommitLimit * (__int64_t)win_perf_info.PageSize;
	return 1;
    case 148: /* mem.cache.bytes */
	if (!have_perf_info) return 0;
	atom->ull = (__uint64_t)win_perf_info.SystemCache * (__uint64_t)win_perf_info.PageSize;
	return 1;
    case 38: /* network.interface.in.packets */
    case 39: /* network.interface.in.bytes */
    case 40: /* network.interface.in.errors */
    case 41: /* network.interface.out.packets */
    case 42: /* network.interface.out.bytes */
    case 43: /* network.interface.out.errors */
    case 44: /* network.interface.total.packets */
    case 45: /* network.interface.total.bytes */
    case 235: /* network.interface.bandwidth */
    case 236: /* network.interface.speed */
    case 237: /* network.interface.baudrate */
	{
	    win_netif_t *nif = lookup_native_netif(inst);
	    if (nif == NULL) return 0;
	    if (item == 38) atom->ull = nif->in_pkts;
	    else if (item == 39) atom->ull = nif->in_bytes;
	    else if (item == 40) atom->ull = nif->in_errs;
	    else if (item == 41) atom->ull = nif->out_pkts;
	    else if (item == 42) atom->ull = nif->out_bytes;
	    else if (item == 43) atom->ull = nif->out_errs;
	    else if (item == 44) atom->ull = nif->in_pkts + nif->out_pkts;
	    else if (item == 45) atom->ull = nif->in_bytes + nif->out_bytes;
	    else if (item == 235) atom->ull = nif->speed_bps;
	    else if (item == 236) atom->f = (float)((double)nif->speed_bps / 8.0 / 1024.0 / 1024.0);
	    else if (item == 237) atom->ul = (__uint32_t)(nif->speed_bps / 8ULL);
	    return 1;
	}
    case 123: /* network.tcp.activeopens */
	if (!have_tcp4_stats) return 0;
	atom->ul = tcp4_stats.dwActiveOpens;
	return 1;
    case 124: /* network.tcp.passiveopens */
	if (!have_tcp4_stats) return 0;
	atom->ul = tcp4_stats.dwPassiveOpens;
	return 1;
    case 125: /* network.tcp.attemptfails */
	if (!have_tcp4_stats) return 0;
	atom->ul = tcp4_stats.dwAttemptFails;
	return 1;
    case 126: /* network.tcp.estabresets */
	if (!have_tcp4_stats) return 0;
	atom->ul = tcp4_stats.dwEstabResets;
	return 1;
    case 127: /* network.tcp.currestab */
	if (!have_tcp4_stats) return 0;
	atom->ul = tcp4_stats.dwCurrEstab;
	return 1;
    case 128: /* network.tcp.insegs */
	if (!have_tcp4_stats) return 0;
	atom->ul = tcp4_stats.dwInSegs;
	return 1;
    case 129: /* network.tcp.outsegs */
	if (!have_tcp4_stats) return 0;
	atom->ul = tcp4_stats.dwOutSegs;
	return 1;
    case 130: /* network.tcp.totalsegs */
	if (!have_tcp4_stats) return 0;
	atom->ul = tcp4_stats.dwInSegs + tcp4_stats.dwOutSegs;
	return 1;
    case 131: /* network.tcp.retranssegs */
	if (!have_tcp4_stats) return 0;
	atom->ul = tcp4_stats.dwRetransSegs;
	return 1;
    case 234: /* kernel.all.uptime */
	atom->ull = GetTickCount64() / 1000ULL;
	return 1;
    case 239: /* pmda.privilege_mode */
	atom->cp = windows_privilege_mode;
	return 1;
    case 240: /* pmda.elevated */
	atom->ul = windows_is_elevated;
	return 1;
    }
    return 0;
}

static pdh_value_t *
find_metric_val(pdh_metric_t *mp, unsigned int inst)
{
    int i;
    if (mp == NULL)
	return NULL;
    if (inst < (unsigned int)mp->num_vals && (unsigned int)mp->vals[inst].inst == inst)
	return (mp->vals[inst].flags & V_COLLECTED) ? &mp->vals[inst] : NULL;
    for (i = 0; i < mp->num_vals; i++) {
	if ((unsigned int)mp->vals[i].inst == inst && (mp->vals[i].flags & V_COLLECTED))
	    return &mp->vals[i];
    }
    return NULL;
}

int
windows_native_fetch_callback(unsigned int domain, unsigned int cluster,
			      unsigned int item, unsigned int inst, pmAtomValue *atom)
{
    unsigned int i;

    if (cluster == CLUSTER_MEMSTAT) {
	if (inst != PM_IN_NULL)
	    return 0;
	switch (item) {
	case 8: /* mem.util.available (KB) */
	    atom->ull = windows_memstat.ullAvailPhys / 1024ULL;
	    return 1;
	case 9: /* mem.util.cached (KB) */
	    if (!have_perf_info) return 0;
	    atom->ull = ((__uint64_t)win_perf_info.SystemCache * (__uint64_t)win_perf_info.PageSize) / 1024ULL;
	    return 1;
	case 10: /* mem.util.committed (KB) */
	    if (!have_perf_info) return 0;
	    atom->ull = ((__uint64_t)win_perf_info.CommitTotal * (__uint64_t)win_perf_info.PageSize) / 1024ULL;
	    return 1;
	case 11: /* mem.util.commit_limit (KB) */
	    if (!have_perf_info) return 0;
	    atom->ull = ((__uint64_t)win_perf_info.CommitLimit * (__uint64_t)win_perf_info.PageSize) / 1024ULL;
	    return 1;
	case 12: /* mem.util.commit_peak (KB) */
	    if (!have_perf_info) return 0;
	    atom->ull = ((__uint64_t)win_perf_info.CommitPeak * (__uint64_t)win_perf_info.PageSize) / 1024ULL;
	    return 1;
	case 13: /* swap.pagesin */
	    {
		pdh_metric_t *mp = windows_find_metric(0, 142);
		pdh_value_t *vp = find_metric_val(mp, PM_IN_NULL);
		atom->ull = vp ? (__uint64_t)vp->atom.ul : 0ULL;
		return 1;
	    }
	case 14: /* swap.pagesout */
	    {
		pdh_metric_t *mp = windows_find_metric(0, 143);
		pdh_value_t *vp = find_metric_val(mp, PM_IN_NULL);
		atom->ull = vp ? (__uint64_t)vp->atom.ul : 0ULL;
		return 1;
	    }
	}
	return 0;
    }

    if (cluster == CLUSTER_PARITY) {
	switch (item) {
	case 0: /* kernel.all.load */
	    if (inst >= 3) return 0;
	    atom->f = win_loadavg[inst];
	    return 1;
	case 1: /* kernel.all.runnable */
	    {
		pdh_metric_t *mp = windows_find_metric(CLUSTER_PARITY, 1);
		pdh_value_t *vp = find_metric_val(mp, PM_IN_NULL);
		atom->ul = vp ? vp->atom.ul : 0;
		return 1;
	    }
	case 2: /* kernel.all.intr */
	    if (have_cpu_perf) {
		__uint64_t total_intr = 0;
		for (i = 0; i < cpu_count_queried; i++)
		    total_intr += (__uint64_t)cpu_perf[i].InterruptCount;
		atom->ull = total_intr;
		return 1;
	    }
	    return 0;
	case 3: /* kernel.all.syscalls */
	    {
		pdh_metric_t *mp = windows_find_metric(CLUSTER_PARITY, 3);
		pdh_value_t *vp = find_metric_val(mp, PM_IN_NULL);
		atom->ull = vp ? (__uint64_t)vp->atom.ul : 0ULL;
		return 1;
	    }
	case 4: /* kernel.all.cpu.dpc */
	    if (have_cpu_perf) {
		__uint64_t sum = 0;
		for (i = 0; i < cpu_count_queried; i++)
		    sum += (__uint64_t)cpu_perf[i].DpcTime.QuadPart;
		atom->ull = sum / 10ULL;
		return 1;
	    }
	    return 0;
	case 5: /* kernel.percpu.cpu.dpc */
	    if (have_cpu_perf && inst < cpu_count_queried) {
		atom->ull = ((__uint64_t)cpu_perf[inst].DpcTime.QuadPart) / 10ULL;
		return 1;
	    }
	    return 0;
	case 6: /* filesys.avail (KB) */
	case 7: /* filesys.mountdir */
	case 8: /* filesys.readonly */
	case 9: /* filesys.type */
	    {
		pmInDom fs_indom = INDOM(domain, FILESYS_INDOM);
		char *name = NULL;
		void *sp = NULL;
		static char mountbuf[16];
		static char fstypebuf[32];
		char rootpath[16] = {0};

		if (pmdaCacheLookup(fs_indom, inst, &name, &sp) != PMDA_CACHE_ACTIVE || name == NULL)
		    return 0;
		if (strlen(name) == 2 && name[1] == ':')
		    pmsprintf(rootpath, sizeof(rootpath), "%s\\", name);
		else
		    pmstrncpy(rootpath, sizeof(rootpath), name);

		if (item == 6) {
		    ULARGE_INTEGER freeCaller, totalBytes, totalFree;
		    if (!GetDiskFreeSpaceExA(rootpath, &freeCaller, &totalBytes, &totalFree))
			return 0;
		    atom->ull = freeCaller.QuadPart / 1024ULL;
		    return 1;
		} else if (item == 7) {
		    pmstrncpy(mountbuf, sizeof(mountbuf), rootpath);
		    atom->cp = mountbuf;
		    return 1;
		} else {
		    DWORD flags = 0;
		    fstypebuf[0] = '\0';
		    if (!GetVolumeInformationA(rootpath, NULL, 0, NULL, NULL, &flags, fstypebuf, sizeof(fstypebuf) - 1))
			return 0;
		    if (item == 8) {
			atom->ul = (flags & FILE_READ_ONLY_VOLUME) ? 1 : 0;
			return 1;
		    } else {
			atom->cp = fstypebuf;
			return 1;
		    }
		}
	    }
	case 10: /* network.interface.in.drops */
	case 11: /* network.interface.out.drops */
	case 12: /* network.interface.up */
	case 13: /* network.interface.mtu */
	    {
		win_netif_t *nif = lookup_native_netif(inst);
		if (nif == NULL) return 0;
		if (item == 10) atom->ull = nif->in_drops;
		else if (item == 11) atom->ull = nif->out_drops;
		else if (item == 12) atom->ul = nif->up;
		else if (item == 13) atom->ul = nif->mtu;
		return 1;
	    }
	case 20: if (!have_tcp6_stats) return 0; atom->ul = tcp6_stats.dwActiveOpens; return 1;
	case 21: if (!have_tcp6_stats) return 0; atom->ul = tcp6_stats.dwPassiveOpens; return 1;
	case 22: if (!have_tcp6_stats) return 0; atom->ul = tcp6_stats.dwAttemptFails; return 1;
	case 23: if (!have_tcp6_stats) return 0; atom->ul = tcp6_stats.dwEstabResets; return 1;
	case 24: if (!have_tcp6_stats) return 0; atom->ul = tcp6_stats.dwCurrEstab; return 1;
	case 25: if (!have_tcp6_stats) return 0; atom->ul = tcp6_stats.dwInSegs; return 1;
	case 26: if (!have_tcp6_stats) return 0; atom->ul = tcp6_stats.dwOutSegs; return 1;
	case 27: if (!have_tcp6_stats) return 0; atom->ul = tcp6_stats.dwInSegs + tcp6_stats.dwOutSegs; return 1;
	case 28: if (!have_tcp6_stats) return 0; atom->ul = tcp6_stats.dwRetransSegs; return 1;
	case 30: if (!have_udp4_stats) return 0; atom->ul = udp4_stats.dwInDatagrams; return 1;
	case 31: if (!have_udp4_stats) return 0; atom->ul = udp4_stats.dwNoPorts; return 1;
	case 32: if (!have_udp4_stats) return 0; atom->ul = udp4_stats.dwInErrors; return 1;
	case 33: if (!have_udp4_stats) return 0; atom->ul = udp4_stats.dwOutDatagrams; return 1;
	case 34: if (!have_udp6_stats) return 0; atom->ul = udp6_stats.dwInDatagrams; return 1;
	case 35: if (!have_udp6_stats) return 0; atom->ul = udp6_stats.dwNoPorts; return 1;
	case 36: if (!have_udp6_stats) return 0; atom->ul = udp6_stats.dwInErrors; return 1;
	case 37: if (!have_udp6_stats) return 0; atom->ul = udp6_stats.dwOutDatagrams; return 1;
	}
	return 0;
    }

    if (cluster == CLUSTER_WIN_KERNEL) {
	switch (item) {
	case 0: atom->ul = timer_cur_100ns; return 1;
	case 1: atom->ul = timer_min_100ns; return 1;
	case 2: atom->ul = timer_max_100ns; return 1;
	case 3: /* kernel.windows.objects.handles */
	    if (have_perf_info) {
		atom->ul = (__uint32_t)win_perf_info.HandleCount;
		return 1;
	    }
	    return 0;
	case 4: case 5: case 6: case 7:
	case 8: case 9: case 10: case 11: case 12:
	case 13: case 14:
	    {
		pdh_metric_t *mp = windows_find_metric(CLUSTER_WIN_KERNEL, item);
		pdh_value_t *vp = find_metric_val(mp, PM_IN_NULL);
		if (!vp) return 0;
		*atom = vp->atom;
		if (item == 13 || item == 14)
		    atom->f = vp->atom.f * 100.0f; /* fraction -> percentage */
		return 1;
	    }
	case 15: /* kernel.percpu.cpu.freq_mhz */
	    if (!have_cpu_power || inst >= windows_ncpu_Fallback) return 0;
	    atom->ul = cpu_power[inst].CurrentMhz;
	    return 1;
	case 16: /* kernel.percpu.cpu.freq_max_mhz */
	case 19: /* hinv.cpu.clock */
	    if (!have_cpu_power || inst >= windows_ncpu_Fallback) return 0;
	    atom->ul = cpu_power[inst].MaxMhz;
	    return 1;
	case 17: /* kernel.percpu.cpu.freq_limit_mhz */
	    if (!have_cpu_power || inst >= windows_ncpu_Fallback) return 0;
	    atom->ul = cpu_power[inst].MhzLimit;
	    return 1;
	case 18: /* kernel.percpu.cpu.throttle_pct */
	    if (!have_cpu_power || inst >= windows_ncpu_Fallback || cpu_power[inst].MaxMhz == 0) return 0;
	    atom->f = (float)(100.0 * (double)cpu_power[inst].CurrentMhz / (double)cpu_power[inst].MaxMhz);
	    return 1;
	}
	return 0;
    }

    if (cluster == CLUSTER_WIN_SERVICE) {
	if (item >= 4 && item <= 6) {
	    if (inst != PM_IN_NULL) return 0;
	    if (item == 4) atom->ul = svc_running_total;
	    else if (item == 5) atom->ul = svc_stopped_total;
	    else if (item == 6) atom->ul = svc_pending_total;
	    return 1;
	}
	for (i = 0; i < (unsigned int)service_count; i++) {
	    if ((unsigned int)service_tab[i].inst == inst) {
		if (item == 0) atom->ul = service_tab[i].state;
		else if (item == 1) atom->cp = service_tab[i].state_str;
		else if (item == 2) atom->ul = service_tab[i].pid;
		else if (item == 3) atom->ul = service_tab[i].flags;
		else return 0;
		return 1;
	    }
	}
	return 0;
    }

    if (cluster == CLUSTER_WIN_SUBSYS) {
	if (inst != PM_IN_NULL)
	    return 0;
	switch (item) {
	case 0: atom->ull = evt_system_records; return 1;
	case 1: atom->ull = evt_application_records; return 1;
	case 2: atom->ull = evt_security_records; return 1;
	case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11:
	    {
		pdh_metric_t *mp = windows_find_metric(CLUSTER_WIN_SUBSYS, item);
		pdh_value_t *vp = find_metric_val(mp, PM_IN_NULL);
		if (!vp) return 0;
		*atom = vp->atom;
		return 1;
	    }
	case 12: atom->ul = gui_gdi_total; return 1;
	case 13: atom->ul = gui_user_total; return 1;
	case 20: atom->ull = scm_guard.timeout_count + windows_workloads_guard_timeouts(); return 1;
	case 21: atom->ul = (scm_guard.responsive && windows_workloads_guard_responsive()) ? 1 : 0; return 1;
	case 22: atom->cp = (char *)hal_get_mode_name(); return 1;
	case 23: atom->cp = (char *)hal_get_hypervisor_name(); return 1;
	case 24: atom->ul = hal_is_virtualized() ? 1 : 0; return 1;
	}
	return 0;
    }

    if (cluster == CLUSTER_PRESSURE) {
	switch (item) {
	case 0: /* kernel.all.pressure.cpu.some.avg */
	    if (inst >= 3) return 0;
	    atom->f = psi_cpu_some.avg[inst];
	    return 1;
	case 1: /* kernel.all.pressure.cpu.some.total */
	    if (inst != PM_IN_NULL) return 0;
	    atom->ull = psi_cpu_some.total;
	    return 1;
	case 2: /* kernel.all.pressure.memory.some.avg */
	    if (inst >= 3) return 0;
	    atom->f = psi_mem_some.avg[inst];
	    return 1;
	case 3: /* kernel.all.pressure.memory.some.total */
	    if (inst != PM_IN_NULL) return 0;
	    atom->ull = psi_mem_some.total;
	    return 1;
	case 4: /* kernel.all.pressure.memory.full.avg */
	    if (inst >= 3) return 0;
	    atom->f = psi_mem_full.avg[inst];
	    return 1;
	case 5: /* kernel.all.pressure.memory.full.total */
	    if (inst != PM_IN_NULL) return 0;
	    atom->ull = psi_mem_full.total;
	    return 1;
	case 6: /* kernel.all.pressure.io.some.avg */
	    if (inst >= 3) return 0;
	    atom->f = psi_io_some.avg[inst];
	    return 1;
	case 7: /* kernel.all.pressure.io.some.total */
	    if (inst != PM_IN_NULL) return 0;
	    atom->ull = psi_io_some.total;
	    return 1;
	case 8: /* kernel.all.pressure.io.full.avg */
	    if (inst >= 3) return 0;
	    atom->f = psi_io_full.avg[inst];
	    return 1;
	case 9: /* kernel.all.pressure.io.full.total */
	    if (inst != PM_IN_NULL) return 0;
	    atom->ull = psi_io_full.total;
	    return 1;
	case 10: /* kernel.all.pressure.irq.full.avg */
	    if (inst >= 3) return 0;
	    atom->f = psi_irq_full.avg[inst];
	    return 1;
	case 11: /* kernel.all.pressure.irq.full.total */
	    if (inst != PM_IN_NULL) return 0;
	    atom->ull = psi_irq_full.total;
	    return 1;
	case 12: /* mem.windows.low_memory_notification */
	    if (inst != PM_IN_NULL) return 0;
	    atom->ul = win_low_mem_notified;
	    return 1;
	case 13: /* mem.windows.high_memory_notification */
	    if (inst != PM_IN_NULL) return 0;
	    atom->ul = win_high_mem_notified;
	    return 1;
	}
	return 0;
    }

    return 0;
}

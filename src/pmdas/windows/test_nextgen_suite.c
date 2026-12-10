/*
 * Gate 7 Unified End-to-End 10,000-Cycle Soak & Verification Suite for
 * MinGW-w64 PCP Next-Generation Windows Uplift:
 * Exercises Foundation Primitives (Gate 1), Storage/FltMgr/S2D/NVMe (Gate 2),
 * Hardware/RAPL/TjMax/GPU/SuperIO (Gate 4), Hyper-V/vSwitch/Containers (Gate 5),
 * and Enterprise Workloads IIS/AD DS/MSSQL with Circuit Breakers (Gate 6)
 * simultaneously across 10,000 rapid fetch cycles.
 */

#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "hypnotoad.h"
#include "indom_registry.h"
#include "nonblocking_guard.h"
#include "hal_mock.h"

int windows_indom_setup[NUMINDOMS];

int
windows_get_core_mhz(unsigned int core_id, unsigned long *cur_mhz, unsigned long *max_mhz)
{
    (void)core_id;
    (void)cur_mhz;
    (void)max_mhz;
    return 0;
}

int
main(void)
{
    hal_config_t hcfg;
    pmAtomValue atom;
    int i, inst_flt, inst_nvme, inst_sock, inst_gpu, inst_vm, inst_iis, inst_sql;

    memset(&hcfg, 0, sizeof(hcfg));
    hcfg.force_mock = true;
    hcfg.mock_socket_count = 2;
    hcfg.mock_core_count = 16;
    hcfg.mock_base_temp_c = 43.0;
    hcfg.mock_base_freq_mhz = 3600.0;
    assert(hal_init(&hcfg) == 0);

    windows_storage_init(79);
    windows_hardware_init(79);
    windows_hyperv_init(79);
    windows_workloads_init(79);

    assert(pmdaCacheLookupName(INDOM(79, MINIFILTER_INDOM), "WdFilter", &inst_flt, NULL) == PMDA_CACHE_ACTIVE);
    assert(pmdaCacheLookupName(INDOM(79, NVME_INDOM), "nvme0", &inst_nvme, NULL) == PMDA_CACHE_ACTIVE);
    assert(pmdaCacheLookupName(INDOM(79, HW_SOCKET_INDOM), "socket0", &inst_sock, NULL) == PMDA_CACHE_ACTIVE);
    assert(pmdaCacheLookupName(INDOM(79, HW_GPU_INDOM), "gpu0_nvidia_rtx", &inst_gpu, NULL) == PMDA_CACHE_ACTIVE);
    assert(pmdaCacheLookupName(INDOM(79, HV_VM_INDOM), "vm0_sql_prod", &inst_vm, NULL) == PMDA_CACHE_ACTIVE);
    assert(pmdaCacheLookupName(INDOM(79, IIS_POOL_INDOM), "DefaultAppPool", &inst_iis, NULL) == PMDA_CACHE_ACTIVE);
    assert(pmdaCacheLookupName(INDOM(79, SQL_INST_INDOM), "MSSQLSERVER", &inst_sql, NULL) == PMDA_CACHE_ACTIVE);

    for (i = 0; i < 10000; i++) {
	windows_storage_fetch_refresh(79);
	windows_hardware_fetch_refresh(79);
	windows_hyperv_fetch_refresh(79);
	windows_workloads_fetch_refresh(79);

	assert(windows_storage_fetch_callback(79, 2, (unsigned int)inst_flt, &atom) == 1);
	assert(windows_storage_fetch_callback(79, 12, (unsigned int)inst_nvme, &atom) == 1);
	assert(windows_hardware_fetch_callback(79, 2, (unsigned int)inst_sock, &atom) == 1);
	assert(windows_hardware_fetch_callback(79, 9, (unsigned int)inst_gpu, &atom) == 1);
	assert(windows_hyperv_fetch_callback(79, 4, (unsigned int)inst_vm, &atom) == 1);
	assert(windows_workloads_fetch_callback(79, 2, (unsigned int)inst_iis, &atom) == 1);
	assert(windows_workloads_fetch_callback(79, 7, PM_IN_NULL, &atom) == 1);
	assert(windows_workloads_fetch_callback(79, 14, (unsigned int)inst_sql, &atom) == 1);
    }

    hal_shutdown();
    printf("[GATE 7 PASS] Unified 10,000-cycle multi-cluster soak suite passed across all NextGen Windows clusters!\n");
    return 0;
}

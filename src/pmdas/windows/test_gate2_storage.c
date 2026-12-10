/*
 * Gate 2 Verification & 10,000-Fetch Stress Test for pmda_windows Storage Cluster:
 * 1. Filter Manager (FltMgr) mini-filter telemetry (disk.fltmgr.*)
 * 2. Storage Spaces Direct (S2D) tiering & rebuild telemetry (disk.s2d.*)
 * 3. Direct NVMe SMART Health Log Page 0x02 telemetry (disk.nvme.*)
 */

#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "hypnotoad.h"
#include "hal_mock.h"

int windows_indom_setup[NUMINDOMS];

int
main(void)
{
    hal_config_t hcfg;
    pmAtomValue atom0, atom1;
    int i, inst_flt, inst_s2d, inst_nvme;

    memset(&hcfg, 0, sizeof(hcfg));
    hcfg.force_mock = true;
    hcfg.mock_socket_count = 2;
    hcfg.mock_core_count = 8;
    hcfg.mock_base_temp_c = 42.0;
    hcfg.mock_base_freq_mhz = 3500.0;
    assert(hal_init(&hcfg) == 0);

    windows_storage_init(79);
    assert(windows_indom_setup[MINIFILTER_INDOM] == 1);
    assert(windows_indom_setup[S2D_POOL_INDOM] == 1);
    assert(windows_indom_setup[NVME_INDOM] == 1);

    assert(pmdaCacheLookupName(INDOM(79, MINIFILTER_INDOM), "WdFilter", &inst_flt, NULL) == PMDA_CACHE_ACTIVE);
    assert(inst_flt >= 0);
    assert(pmdaCacheLookupName(INDOM(79, S2D_POOL_INDOM), "S2D_ClusterPool0", &inst_s2d, NULL) == PMDA_CACHE_ACTIVE);
    assert(inst_s2d >= 0);
    assert(pmdaCacheLookupName(INDOM(79, NVME_INDOM), "nvme0", &inst_nvme, NULL) == PMDA_CACHE_ACTIVE);
    assert(inst_nvme >= 0);

    /* Verify initial FltMgr altitude & latency */
    assert(windows_storage_fetch_callback(79, 0, (unsigned int)inst_flt, &atom0) == 1);
    assert(atom0.ul == 328010U);
    assert(windows_storage_fetch_callback(79, 1, (unsigned int)inst_flt, &atom0) == 1);
    assert(windows_storage_fetch_callback(79, 2, (unsigned int)inst_flt, &atom1) == 1);
    assert(atom1.d > 10.0);

    /* Verify S2D pool metrics */
    assert(windows_storage_fetch_callback(79, 3, (unsigned int)inst_s2d, &atom1) == 1);
    assert(atom1.d > 90.0 && atom1.d <= 100.0);
    assert(windows_storage_fetch_callback(79, 4, (unsigned int)inst_s2d, &atom1) == 1);
    assert(atom1.d > 90.0 && atom1.d <= 100.0);
    assert(windows_storage_fetch_callback(79, 5, (unsigned int)inst_s2d, &atom1) == 1);
    assert(atom1.d == 100.0);
    assert(windows_storage_fetch_callback(79, 6, (unsigned int)inst_s2d, &atom1) == 1);
    assert(atom1.ul == 0U);

    /* Verify NVMe SMART metrics */
    assert(windows_storage_fetch_callback(79, 7, (unsigned int)inst_nvme, &atom1) == 1);
    assert(atom1.ul <= 100U);
    assert(windows_storage_fetch_callback(79, 8, (unsigned int)inst_nvme, &atom1) == 1);
    assert(atom1.ul == 100U);
    assert(windows_storage_fetch_callback(79, 9, (unsigned int)inst_nvme, &atom1) == 1);
    assert(atom1.d > 20.0 && atom1.d < 90.0);
    assert(windows_storage_fetch_callback(79, 12, (unsigned int)inst_nvme, &atom0) == 1);

    /* 10,000-cycle refresh and fetch stress test */
    for (i = 0; i < 10000; i++) {
	windows_storage_fetch_refresh(79);
	assert(windows_storage_fetch_callback(79, 1, (unsigned int)inst_flt, &atom1) == 1);
	assert(windows_storage_fetch_callback(79, 12, (unsigned int)inst_nvme, &atom1) == 1);
    }
    assert(atom1.ull > atom0.ull);

    /* Out-of-bounds instance & item checks */
    assert(windows_storage_fetch_callback(79, 0, 99999U, &atom1) == 0);
    assert(windows_storage_fetch_callback(79, 99, (unsigned int)inst_nvme, &atom1) == 0);

    hal_shutdown();
    printf("[GATE 2 PASS] Verified 10,000 storage fetch cycles (FltMgr, S2D, NVMe SMART)!\n");
    return 0;
}

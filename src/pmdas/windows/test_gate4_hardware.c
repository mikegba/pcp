/*
 * Gate 4 Verification & 10,000-Fetch Stress Test for pmda_windows Hardware Cluster:
 * 1. Per-socket CPU/DRAM RAPL energy, power & TjMax thermals (hardware.cpu.*)
 * 2. Dynamic NVML GPU telemetry with Dual-Mode HAL fallback (hardware.gpu.*)
 * 3. Super I/O fan RPM and voltage rail telemetry (hardware.fans.*, hardware.voltage.*)
 */

#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "hypnotoad.h"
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
    pmAtomValue atom0, atom1;
    int i, inst_sock, inst_gpu, inst_fan, inst_rail;

    memset(&hcfg, 0, sizeof(hcfg));
    hcfg.force_mock = true;
    hcfg.mock_socket_count = 2;
    hcfg.mock_core_count = 8;
    hcfg.mock_base_temp_c = 44.0;
    hcfg.mock_base_freq_mhz = 3500.0;
    assert(hal_init(&hcfg) == 0);

    windows_hardware_init(79);
    assert(windows_indom_setup[HW_SOCKET_INDOM] == 1);
    assert(windows_indom_setup[HW_GPU_INDOM] == 1);
    assert(windows_indom_setup[HW_FAN_INDOM] == 1);
    assert(windows_indom_setup[HW_VOLTAGE_INDOM] == 1);

    assert(pmdaCacheLookupName(INDOM(79, HW_SOCKET_INDOM), "socket0", &inst_sock, NULL) == PMDA_CACHE_ACTIVE);
    assert(pmdaCacheLookupName(INDOM(79, HW_GPU_INDOM), "gpu0_nvidia_rtx", &inst_gpu, NULL) == PMDA_CACHE_ACTIVE);
    assert(pmdaCacheLookupName(INDOM(79, HW_FAN_INDOM), "cpu_fan0", &inst_fan, NULL) == PMDA_CACHE_ACTIVE);
    assert(pmdaCacheLookupName(INDOM(79, HW_VOLTAGE_INDOM), "vcore_mv", &inst_rail, NULL) == PMDA_CACHE_ACTIVE);

    /* Verify initial socket TjMax, temperature, energy & power */
    assert(windows_hardware_fetch_callback(79, 0, (unsigned int)inst_sock, &atom0) == 1);
    assert(atom0.d == 100.0);
    assert(windows_hardware_fetch_callback(79, 1, (unsigned int)inst_sock, &atom0) == 1);
    assert(atom0.d > 20.0 && atom0.d < 100.0);
    assert(windows_hardware_fetch_callback(79, 2, (unsigned int)inst_sock, &atom0) == 1);
    assert(windows_hardware_fetch_callback(79, 4, (unsigned int)inst_sock, &atom1) == 1);
    assert(atom1.d > 10.0);

    /* Verify per-core temp & frequency */
    assert(windows_hardware_fetch_callback(79, 7, 0U, &atom1) == 1);
    assert(atom1.d > 20.0 && atom1.d < 100.0);
    assert(windows_hardware_fetch_callback(79, 8, 0U, &atom1) == 1);
    assert(atom1.d > 1000.0);

    /* Verify GPU telemetry */
    assert(windows_hardware_fetch_callback(79, 9, (unsigned int)inst_gpu, &atom1) == 1);
    assert(atom1.ul <= 100U);
    assert(windows_hardware_fetch_callback(79, 11, (unsigned int)inst_gpu, &atom1) == 1);
    assert(atom1.ull == 16384ULL);

    /* Verify Super I/O fan & voltage */
    assert(windows_hardware_fetch_callback(79, 16, (unsigned int)inst_fan, &atom1) == 1);
    assert(atom1.ul == 1450U);
    assert(windows_hardware_fetch_callback(79, 17, (unsigned int)inst_rail, &atom1) == 1);
    assert(atom1.ul == 1215U);

    /* 10,000-cycle refresh and RAPL energy monotonicity check */
    for (i = 0; i < 10000; i++) {
	windows_hardware_fetch_refresh(79);
	assert(windows_hardware_fetch_callback(79, 2, (unsigned int)inst_sock, &atom1) == 1);
    }
    assert(atom1.ull > atom0.ull);

    /* Out-of-bounds instance & item checks */
    assert(windows_hardware_fetch_callback(79, 0, 99999U, &atom1) == 0);
    assert(windows_hardware_fetch_callback(79, 99, (unsigned int)inst_sock, &atom1) == 0);

    hal_shutdown();
    printf("[GATE 4 PASS] Verified 10,000 hardware fetch cycles (RAPL, TjMax, GPU, Super I/O)!\n");
    return 0;
}

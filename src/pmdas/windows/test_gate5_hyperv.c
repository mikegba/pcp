/*
 * Gate 5 Verification & 10,000-Cycle Dynamic VM Churn Stress Test for
 * pmda_windows Hyper-V, VP Wait Time, vSwitch & WSL2/Containers Cluster:
 * 1. Hyper-V root hypervisor counters (hyperv.root.*)
 * 2. Dynamic VM registration/deregistration & VP wait time (hyperv.vm.*)
 * 3. Virtual Network Switch (vSwitch) & WSL2/Containers (hyperv.vswitch.*, hyperv.container.*)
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
    int i, inst_vm, inst_vs, inst_ctr;

    memset(&hcfg, 0, sizeof(hcfg));
    hcfg.force_mock = true;
    hcfg.mock_socket_count = 2;
    hcfg.mock_core_count = 12;
    assert(hal_init(&hcfg) == 0);

    windows_hyperv_init(79);
    assert(windows_indom_setup[HV_VM_INDOM] == 1);
    assert(windows_indom_setup[HV_VSWITCH_INDOM] == 1);
    assert(windows_indom_setup[HV_CONTAINER_INDOM] == 1);

    assert(pmdaCacheLookupName(INDOM(79, HV_VM_INDOM), "vm0_sql_prod", &inst_vm, NULL) == PMDA_CACHE_ACTIVE);
    assert(pmdaCacheLookupName(INDOM(79, HV_VSWITCH_INDOM), "vSwitch_External_NIC0", &inst_vs, NULL) == PMDA_CACHE_ACTIVE);
    assert(pmdaCacheLookupName(INDOM(79, HV_CONTAINER_INDOM), "wsl2_ubuntu_2404", &inst_ctr, NULL) == PMDA_CACHE_ACTIVE);

    /* 1. Verify Hyper-V root partition counters */
    assert(windows_hyperv_fetch_callback(79, 0, PM_IN_NULL, &atom0) == 1);
    assert(atom0.ull >= 1840000ULL);
    assert(windows_hyperv_fetch_callback(79, 3, PM_IN_NULL, &atom1) == 1);
    assert(atom1.ul == 12U);
    assert(windows_hyperv_fetch_callback(79, 0, 0U, &atom1) == 0);

    /* 2. Verify initial VM, vSwitch & Container metrics */
    assert(windows_hyperv_fetch_callback(79, 4, (unsigned int)inst_vm, &atom1) == 1);
    assert(windows_hyperv_fetch_callback(79, 5, (unsigned int)inst_vm, &atom1) == 1);
    assert(windows_hyperv_fetch_callback(79, 6, (unsigned int)inst_vm, &atom1) == 1);
    assert(atom1.ul == 16384U);
    assert(windows_hyperv_fetch_callback(79, 8, (unsigned int)inst_vs, &atom1) == 1);
    assert(windows_hyperv_fetch_callback(79, 13, (unsigned int)inst_ctr, &atom1) == 1);

    /* 3. 10,000-cycle dynamic VM lifecycle churn + fetch stress test */
    for (i = 0; i < 10000; i++) {
	int dyn_inst = -1;
	assert(windows_hyperv_register_vm(79, "vm_ephemeral_ci", 4096U, 3200U) >= 0);
	assert(pmdaCacheLookupName(INDOM(79, HV_VM_INDOM), "vm_ephemeral_ci", &dyn_inst, NULL) == PMDA_CACHE_ACTIVE);
	assert(windows_hyperv_fetch_callback(79, 6, (unsigned int)dyn_inst, &atom1) == 1);
	assert(atom1.ul == 4096U);
	assert(windows_hyperv_unregister_vm(79, "vm_ephemeral_ci") == 1);
	assert(windows_hyperv_fetch_callback(79, 6, (unsigned int)dyn_inst, &atom1) == 0);
	windows_hyperv_fetch_refresh(79);
    }

    assert(windows_hyperv_fetch_callback(79, 0, PM_IN_NULL, &atom1) == 1);
    assert(atom1.ull > atom0.ull);

    hal_shutdown();
    printf("[GATE 5 PASS] Verified 10,000 Hyper-V dynamic VM churn & fetch cycles!\n");
    return 0;
}

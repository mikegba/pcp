/*
 * Gate 1 Verification & 10,000-Iteration Stress Test for pmda_windows Foundation:
 * 1. pcp_dyn_indom_t zero-allocation O(1) dynamic instance registry
 * 2. pcp_service_guard_t non-blocking circuit breaker
 * 3. Dual-Mode HAL (hal_mock.h / hal.c) monotonic RAPL counters & CPUID detection
 */

#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "indom_registry.h"
#include "nonblocking_guard.h"
#include "hal_mock.h"

int
main(void)
{
    pcp_dyn_indom_t reg;
    pmdaIndom indom_entry;
    pcp_service_guard_t guard;
    hal_config_t hcfg;
    hal_cpu_package_t pkg0, pkg1;
    uint32_t pkg_count = 0;
    double freq_mhz = 0.0, temp_c = 0.0;
    int i, id0, id1;

    memset(&indom_entry, 0, sizeof(indom_entry));
    pcp_dyn_indom_init(&reg);

    /* 1. 10,000-cycle dynamic instance registration/deregistration stress test */
    for (i = 0; i < 10000; ++i) {
	id0 = pcp_dyn_indom_register(&reg, &indom_entry, "vm-prod-db-01");
	id1 = pcp_dyn_indom_register(&reg, &indom_entry, "vm-prod-web-02");
	assert(id0 >= 0 && id1 >= 0 && id0 != id1);
	assert(reg.active_count == 2);
	assert(indom_entry.it_numinst == 2);
	assert(pcp_dyn_indom_lookup(&reg, (unsigned int)id0) != NULL);

	/* Idempotent re-registration returns same slot */
	assert(pcp_dyn_indom_register(&reg, &indom_entry, "vm-prod-db-01") == id0);

	assert(pcp_dyn_indom_unregister(&reg, &indom_entry, "vm-prod-db-01") == true);
	assert(reg.active_count == 1);
	assert(pcp_dyn_indom_unregister(&reg, &indom_entry, "vm-prod-web-02") == true);
	assert(reg.active_count == 0);
    }

    /* 2. Non-blocking circuit-breaker & half-open cooldown verification */
    pcp_service_guard_init(&guard, 50);
    assert(pcp_service_guard_check(&guard) == true);
    assert(guard.timeout_count == 0);
    pcp_service_guard_record_duration_tick(&guard, 120, 1000ULL); /* Exceeds 50ms budget at t=1000ms */
    assert(guard.responsive == false);
    assert(guard.timeout_count == 1);
    assert(pcp_service_guard_check_tick(&guard, 2000ULL) == false); /* Before 5000ms cooldown */
    assert(guard.timeout_count == 2);
    assert(pcp_service_guard_check_tick(&guard, 6500ULL) == true);  /* Half-open retry after cooldown */
    assert(guard.responsive == true);
    pcp_service_guard_set_responsive(&guard, false); /* Explicit fault-injection lock */
    assert(pcp_service_guard_check_tick(&guard, 20000ULL) == false);
    pcp_service_guard_set_responsive(&guard, true);
    assert(pcp_service_guard_check(&guard) == true);

    /* 3. Dual-Mode HAL 10,000-update monotonic RAPL energy verification */
    memset(&hcfg, 0, sizeof(hcfg));
    hcfg.force_mock = true;
    hcfg.mock_socket_count = 2;
    hcfg.mock_core_count = 16;
    hcfg.mock_base_temp_c = 44.0;
    hcfg.mock_base_freq_mhz = 3600.0;

    assert(hal_init(&hcfg) == 0);
    assert(hal_get_mode() == HAL_MODE_MOCK_FALLBACK);
    assert(strcmp(hal_get_mode_name(), "mock_fallback") == 0);
    assert(hal_get_hypervisor_name() != NULL && strlen(hal_get_hypervisor_name()) > 0);
    assert(hal_get_cpu_package_count(&pkg_count) == 0 && pkg_count == 2);
    assert(hal_get_cpu_package_metrics(0, &pkg0) == 0);

    for (i = 0; i < 10000; ++i) {
	assert(hal_update() == 0);
    }
    assert(hal_get_cpu_package_metrics(0, &pkg1) == 0);
    assert(pkg1.energy_microjoules > pkg0.energy_microjoules);
    assert(pkg1.dram_energy_uj > pkg0.dram_energy_uj);
    assert(pkg1.tjmax_celsius == 100.0);
    assert(hal_get_core_frequency_mhz(0, &freq_mhz) == 0 && freq_mhz > 1000.0);
    assert(hal_get_core_temp_celsius(0, &temp_c) == 0 && temp_c > 20.0 && temp_c < 100.0);

    hal_shutdown();
    printf("[GATE 1 PASS] Verified 10,000 dynamic indom cycles, circuit-breaker guard, and Dual-Mode HAL!\n");
    return 0;
}

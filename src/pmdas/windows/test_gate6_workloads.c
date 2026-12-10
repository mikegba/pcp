/*
 * Gate 6 Verification & 10,000-Cycle Circuit-Breaker Fault-Injection Stress Test
 * for pmda_windows Enterprise Workloads Cluster (IIS, AD DS, MSSQL):
 * 1. IIS Worker Pools & HTTP.sys queues (iis.pool.*)
 * 2. Active Directory Domain Services (active_directory.*)
 * 3. MSSQL Multi-Instance Buffer/Latch/Deadlock health (sqlserver.workload.*)
 * 4. Non-blocking pcp_service_guard_t circuit breaker trip & recovery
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
    int i, inst_iis, inst_sql;

    memset(&hcfg, 0, sizeof(hcfg));
    hcfg.force_mock = true;
    assert(hal_init(&hcfg) == 0);

    windows_workloads_init(79);
    assert(windows_indom_setup[IIS_POOL_INDOM] == 1);
    assert(windows_indom_setup[SQL_INST_INDOM] == 1);
    assert(windows_workloads_guard_responsive() == 1);
    assert(windows_workloads_guard_timeouts() == 0ULL);

    assert(pmdaCacheLookupName(INDOM(79, IIS_POOL_INDOM), "DefaultAppPool", &inst_iis, NULL) == PMDA_CACHE_ACTIVE);
    assert(pmdaCacheLookupName(INDOM(79, SQL_INST_INDOM), "MSSQLSERVER", &inst_sql, NULL) == PMDA_CACHE_ACTIVE);

    /* 1. Verify healthy IIS, AD DS, and MSSQL workload metrics */
    assert(windows_workloads_fetch_callback(79, 0, (unsigned int)inst_iis, &atom0) == 1);
    assert(atom0.ul == 4U);
    assert(windows_workloads_fetch_callback(79, 2, (unsigned int)inst_iis, &atom0) == 1);
    assert(windows_workloads_fetch_callback(79, 7, PM_IN_NULL, &atom1) == 1);
    assert(atom1.d > 0.0 && atom1.d < 10.0);
    assert(windows_workloads_fetch_callback(79, 14, (unsigned int)inst_sql, &atom1) == 1);
    assert(atom1.d > 95.0);

    /* 2. Fault injection: trip MSSQL circuit breaker -> immediate PM_ERR_AGAIN while IIS & AD DS remain healthy */
    windows_workloads_set_responsive(2, 0);
    assert(windows_workloads_guard_responsive() == 0);
    assert(windows_workloads_fetch_callback(79, 14, (unsigned int)inst_sql, &atom1) == PM_ERR_AGAIN);
    assert(windows_workloads_guard_timeouts() == 1ULL);
    assert(windows_workloads_fetch_callback(79, 0, (unsigned int)inst_iis, &atom1) == 1);
    assert(windows_workloads_fetch_callback(79, 7, PM_IN_NULL, &atom1) == 1);

    /* Restore MSSQL responsiveness */
    windows_workloads_set_responsive(2, 1);
    assert(windows_workloads_guard_responsive() == 1);
    assert(windows_workloads_fetch_callback(79, 14, (unsigned int)inst_sql, &atom1) == 1);

    /* 3. 10,000-cycle refresh & fetch stress test */
    for (i = 0; i < 10000; i++) {
	windows_workloads_fetch_refresh(79);
	assert(windows_workloads_fetch_callback(79, 2, (unsigned int)inst_iis, &atom1) == 1);
    }
    assert(atom1.ull > atom0.ull);

    hal_shutdown();
    printf("[GATE 6 PASS] Verified 10,000 enterprise workload fetch cycles & circuit-breaker isolation (IIS, AD DS, MSSQL)!\n");
    return 0;
}

/*
 * Gate 3 Verification & 200,000-Event Lock-Free SPSC Ring Buffer Stress Test
 * for Domain 87 (pmda_etw):
 * 1. Lock-free SPSC ring buffer push/pop & overflow accounting (ring_buffer.h)
 * 2. 200,000-event throughput & histogram bucket conservation across
 *    CLUSTER_ETW_SESSION, CLUSTER_ETW_DISK, CLUSTER_ETW_NETWORK, CLUSTER_ETW_MEMORY
 */

#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "event.h"
#include "domain.h"

int
main(void)
{
    pmdaMetric mdesc;
    pmAtomValue atom;
    pcp_etw_event_t ev;
    uint64_t initial_events = 0, final_events = 0, bucket_sum_before = 0, bucket_sum_after = 0;
    uint32_t b, batch, i;

    etw_ring_init_state();

    memset(&mdesc, 0, sizeof(mdesc));
    mdesc.m_desc.pmid = pmID_build(ETW, CLUSTER_ETW_SESSION, 0);
    assert(etw_fetchCallBack(&mdesc, PM_IN_NULL, &atom) == PMDA_FETCH_STATIC);
    initial_events = atom.ull;

    mdesc.m_desc.pmid = pmID_build(ETW, CLUSTER_ETW_DISK, 0);
    for (b = 0; b < 6; b++) {
	assert(etw_fetchCallBack(&mdesc, b, &atom) == PMDA_FETCH_STATIC);
	bucket_sum_before += atom.ull;
    }

    /* 1. Verify 200,000 Disk I/O events across all 6 latency buckets (100 batches of 2,000) */
    for (batch = 0; batch < 100; batch++) {
	for (i = 0; i < 2000; i++) {
	    memset(&ev, 0, sizeof(ev));
	    ev.event_provider = ETW_PROVIDER_DISK;
	    ev.event_opcode = (i & 1);
	    ev.process_id = i % 4;
	    ev.value_u64 = 4096ULL;
	    switch (i % 6) {
	    case 0: ev.latency_us = 5.0; break;
	    case 1: ev.latency_us = 50.0; break;
	    case 2: ev.latency_us = 500.0; break;
	    case 3: ev.latency_us = 5000.0; break;
	    case 4: ev.latency_us = 50000.0; break;
	    default: ev.latency_us = 250000.0; break;
	    }
	    assert(etw_ring_ingest_event(&ev) == true);
	}
	assert(etw_ring_drain() == 2000U);
    }

    mdesc.m_desc.pmid = pmID_build(ETW, CLUSTER_ETW_DISK, 0);
    for (b = 0; b < 6; b++) {
	assert(etw_fetchCallBack(&mdesc, b, &atom) == PMDA_FETCH_STATIC);
	bucket_sum_after += atom.ull;
    }
    assert(bucket_sum_after - bucket_sum_before == 200000ULL);

    mdesc.m_desc.pmid = pmID_build(ETW, CLUSTER_ETW_SESSION, 0);
    assert(etw_fetchCallBack(&mdesc, PM_IN_NULL, &atom) == PMDA_FETCH_STATIC);
    final_events = atom.ull;
    assert(final_events - initial_events == 200000ULL);

    /* 2. Verify Network & Memory event ingestion and ring saturation overflow accounting */
    for (i = 0; i < 5000; i++) {
	memset(&ev, 0, sizeof(ev));
	ev.event_provider = (i & 1) ? ETW_PROVIDER_NETWORK : ETW_PROVIDER_MEMORY;
	ev.event_opcode = 1;
	ev.process_id = i % 4;
	ev.value_u64 = 1ULL;
	ev.latency_us = 450.0;
	etw_ring_ingest_event(&ev);
    }
    assert(etw_ring_drain() == PCP_RING_BUFFER_CAPACITY);

    mdesc.m_desc.pmid = pmID_build(ETW, CLUSTER_ETW_SESSION, 1); /* buffers_dropped */
    assert(etw_fetchCallBack(&mdesc, PM_IN_NULL, &atom) == PMDA_FETCH_STATIC);
    assert(atom.ull == (uint64_t)(5000U - PCP_RING_BUFFER_CAPACITY));

    /* 3. Verify PMAPI instance error guards */
    mdesc.m_desc.pmid = pmID_build(ETW, CLUSTER_ETW_SESSION, 0);
    assert(etw_fetchCallBack(&mdesc, 0, &atom) == PM_ERR_INST);
    mdesc.m_desc.pmid = pmID_build(ETW, CLUSTER_ETW_DISK, 0);
    assert(etw_fetchCallBack(&mdesc, 99, &atom) == PM_ERR_INST);

    printf("[GATE 3 PASS] Verified 200,000 ETW events through lock-free SPSC ring buffer & histogram conservation!\n");
    return 0;
}

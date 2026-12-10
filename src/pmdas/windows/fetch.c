/*
 * Copyright (c) 2008-2010 Aconex.  All Rights Reserved.
 * Copyright (c) 2004 Silicon Graphics, Inc.  All Rights Reserved.
 * 
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 * 
 * This program is distributed in the hope that it will be useful, but
 * WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY
 * or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License
 * for more details.
 */

#include "hypnotoad.h"

MEMORYSTATUSEX	windows_memstat;

void
windows_fetch_memstat(void)
{
    ZeroMemory(&windows_memstat, sizeof(MEMORYSTATUSEX));
    windows_memstat.dwLength = sizeof(MEMORYSTATUSEX);
    GlobalMemoryStatusEx(&windows_memstat);
}

int
windows_extract_counter_value(pdh_metric_t *mp, PDH_HCOUNTER counthdl, pdh_value_t *vp)
{
    PDH_STATUS pdhsts;
    int sts = -1;

    if ((mp->ctype == PERF_ELAPSED_TIME) ||
	mp->ctype == PERF_LARGE_RAW_FRACTION ||
	mp->ctype == PERF_AVERAGE_BULK) {
	PDH_FMT_COUNTERVALUE fmt;
	DWORD type;

	if (mp->ctype == PERF_ELAPSED_TIME || mp->ctype == PERF_AVERAGE_BULK)
	    type = PDH_FMT_LARGE;
	else	/* PERF_LARGE_RAW_FRACTION */
	    type = PDH_FMT_DOUBLE;

	pdhsts = PdhGetFormattedCounterValue(counthdl, type, NULL, &fmt);
	if (pdhsts != ERROR_SUCCESS) {
	    if ((vp->flags & V_ERROR_SEEN) == 0) {
		pmNotifyErr(LOG_ERR, "Error: PdhGetFormattedCounterValue "
			    "failed for metric %s inst %d: %s\n",
			    pmIDStr(mp->desc.pmid), vp->inst, pdherrstr(pdhsts));
		vp->flags |= V_ERROR_SEEN;
	    }
	    vp->flags = V_NONE;	/* no values for you! */
	} else if (mp->ctype == PERF_ELAPSED_TIME || mp->ctype == PERF_AVERAGE_BULK) {
	    vp->atom.ull = fmt.largeValue;
	    sts = 0;
	} else {	/* PERF_LARGE_RAW_FRACTION */
	    vp->atom.d = fmt.doubleValue;
	    sts = 0;
	}
    } else {
	PDH_RAW_COUNTER	raw;

	pdhsts = PdhGetRawCounterValue(counthdl, NULL, &raw);
	if (pdhsts != ERROR_SUCCESS) {
	    pmNotifyErr(LOG_ERR, "pdh_fetch: Error: PdhGetRawCounterValue "
				"failed for metric %s inst %d: %s\n",
			pmIDStr(mp->desc.pmid), vp->inst, pdherrstr(pdhsts));
	    vp->flags = V_NONE;	/* no values for you! */
	} else {
	    switch (mp->ctype) {
		case PERF_COUNTER_COUNTER:
		case PERF_COUNTER_RAWCOUNT:
		    /* these counters are only 32-bit */
		    vp->atom.ul = (__uint32_t)raw.FirstValue;
		    break;

		case PERF_100NSEC_TIMER:
		case PERF_PRECISION_100NS_TIMER:
		    /* convert 100nsec units to usec */
		    vp->atom.ull = raw.FirstValue / 10;
		    break;

		case PERF_RAW_FRACTION:
		    /* v1 / v2 as fraction (guard against SecondValue == 0) */
		    vp->atom.f = (raw.SecondValue != 0)
				 ? ((float)raw.FirstValue / (float)raw.SecondValue)
				 : 0.0f;
		    break;

		case PERF_AVERAGE_TIMER:
		    /* raw FirstValue (100ns ticks) / SecondValue (ops) -> usec */
		    vp->atom.ull = (raw.SecondValue != 0)
				   ? ((unsigned long long)(raw.FirstValue / 10) / (unsigned long long)raw.SecondValue)
				   : 0ULL;
		    break;

		case PERF_COUNTER_BULK_COUNT:
		case PERF_COUNTER_LARGE_RAWCOUNT:
		default:
		    vp->atom.ull = raw.FirstValue;
	    }
	    sts = 0;
	}
    }
    return sts;
}

/*
 * Instantiate a value for a single metric-instance pair
 */
int
windows_collect_metric(pdh_metric_t *mp, LPSTR pat, pdh_value_t *vp)
{
    PDH_STATUS  	pdhsts;
    PDH_HQUERY		queryhdl = NULL;
    PDH_HCOUNTER	counthdl = NULL;
    int			sts = -1;

    if (mp->flags & M_NOVALUES)
	return sts;

    pdhsts = PdhOpenQueryA(NULL, 0, &queryhdl);
    if (pdhsts != ERROR_SUCCESS) {
	pmNotifyErr(LOG_ERR, "windows_open: PdhOpenQueryA failed: %s\n",
			pdherrstr(pdhsts));
	return sts;
    }

    pdhsts = PdhAddCounterA(queryhdl, pat, vp->inst, &counthdl);
    if (pdhsts != ERROR_SUCCESS) {
	pmNotifyErr(LOG_ERR, "windows_open: Warning: PdhAddCounterA "
				"@ pmid=%s pat=\"%s\": %s\n",
			    pmIDStr(mp->desc.pmid), pat, pdherrstr(pdhsts));
	PdhCloseQuery(queryhdl);
	return sts;
    }

    pdhsts = PdhCollectQueryData(queryhdl);
    if (pdhsts != ERROR_SUCCESS) {
	if ((vp->flags & V_ERROR_SEEN) == 0) {
	    if (!(mp->flags & M_OPTIONAL))
		pmNotifyErr(LOG_ERR, "pdh_fetch: Error: PdhCollectQueryData "
				   "failed for metric %s pat %s: %s\n",
			pmIDStr(mp->desc.pmid), pat, pdherrstr(pdhsts));
	    vp->flags |= V_ERROR_SEEN;
	}
    } else {
	sts = windows_extract_counter_value(mp, counthdl, vp);
    }
    PdhRemoveCounter(counthdl);
    PdhCloseQuery(queryhdl);
    return sts;
}

void
windows_collect_callback(pdh_metric_t *pmp, LPTSTR pat, pdh_value_t *pvp)
{
    windows_verify_callback(pmp, pat, pvp);

    if (!(pvp->flags & V_COLLECTED))
	if (windows_collect_metric(pmp, pat, pvp) == 0)
	    pvp->flags |= V_COLLECTED;
}

/*
 * Called before each PMDA fetch ... force value refreshes for
 * requested metrics here; and special case any derived metrics.
 */
void
windows_fetch_refresh(int numpmid, pmID pmidlist[], pmdaExt *pmda)
{
    int	i, j, extra_filesys = 0, extra_memstat = 0;
    int extra_hinv_ncpu = -1, extra_hinv_ndisk = -1;
    int extra_network = -1;
    int need_parity = 0, need_win_kernel = 0, need_win_service = 0, need_win_subsys = 0;
    int need_storage = 0, need_hardware = 0, need_hyperv = 0, need_workloads = 0;

    for (i = 0; i < NUMINDOMS; i++)
	windows_indom_reset[i] = 0;

    for (i = 0; i < metricdesc_sz; i++)
	for (j = 0; j < metricdesc[i].num_vals; j++)
	    metricdesc[i].vals[j].flags = V_NONE;

    for (i = 0; i < numpmid; i++) {
	unsigned int cluster = pmID_cluster(pmidlist[i]);
	unsigned int item = pmID_item(pmidlist[i]);
	pdh_metric_t *mp;

	if (cluster == CLUSTER_MEMSTAT) {
	    extra_memstat = 1;
	    continue;
	} else if (cluster == CLUSTER_PARITY) {
	    need_parity = 1;
	    mp = windows_find_metric(cluster, item);
	    if (mp != NULL && mp->pat[0] == '\\')
		windows_visit_metric(mp, windows_collect_callback);
	    continue;
	} else if (cluster == CLUSTER_WIN_KERNEL) {
	    need_win_kernel = 1;
	    mp = windows_find_metric(cluster, item);
	    if (mp != NULL && mp->pat[0] == '\\')
		windows_visit_metric(mp, windows_collect_callback);
	    continue;
	} else if (cluster == CLUSTER_WIN_SERVICE) {
	    need_win_service = 1;
	    continue;
	} else if (cluster == CLUSTER_WIN_SUBSYS) {
	    need_win_subsys = 1;
	    mp = windows_find_metric(cluster, item);
	    if (mp != NULL && mp->pat[0] == '\\')
		windows_visit_metric(mp, windows_collect_callback);
	    continue;
	} else if (cluster == CLUSTER_PRESSURE) {
	    need_parity = 1;
	    need_win_kernel = 1;
	    continue;
	} else if (cluster == CLUSTER_STORAGE_WIN) {
	    need_storage = 1;
	    continue;
	} else if (cluster == CLUSTER_HARDWARE) {
	    need_hardware = 1;
	    continue;
	} else if (cluster == CLUSTER_HYPERV) {
	    need_hyperv = 1;
	    continue;
	} else if (cluster == CLUSTER_WORKLOADS) {
	    need_workloads = 1;
	    continue;
	} else if (cluster != CLUSTER_PDH) {
	    continue;
	}

	if (item == 106 || (item >= 28 && item <= 31) || item == 136 || item == 148 || item == 8 || item == 9 || item == 173)
	    extra_memstat = 1;
	if (item == 107 && extra_hinv_ncpu == -1)
	    extra_hinv_ncpu = 1;
	else if (item == 108 && extra_hinv_ndisk == -1)
	    extra_hinv_ndisk = 1;
	else if (item == 67 || (item >= 117 && item <= 119) || item == 232)
	    extra_filesys = 1;
	else if (item >= 236 && item <= 237 && extra_network == -1)
	    extra_network = 1;
	else if (item == 234 || (item >= 239 && item <= 240))
	    continue;
	else if (item >= 0 && item <= 7) {
	    extra_hinv_ncpu = 0;
	    need_parity = 1;
	    continue;
	} else {
	    if ((item >=  21 && item <=  26) || item ==  68 ||
		     (item >= 217 && item <= 219) || item == 101 ||
		     (item >= 226 && item <= 231) || item == 133)
		extra_hinv_ndisk = 0;
	    else if (item == 235 || (item >= 38 && item <= 45) || (item >= 123 && item <= 131)) {
		if (item == 235)
		    extra_network = 0;
		need_parity = 1;
	    }

	    mp = windows_find_metric(0, item);
	    if (mp != NULL && mp->pat[0] == '\\')
		windows_visit_metric(mp, windows_collect_callback);
	}
    }

    if (extra_memstat)
	windows_fetch_memstat();
    if (extra_hinv_ncpu == 1) {
	pdh_metric_t *mp = windows_find_metric(0, 4);
	if (mp) windows_visit_metric(mp, NULL);
	windows_native_refresh_indom(CPU_INDOM, INDOM(pmda->e_domain, CPU_INDOM));
    }
    if (extra_hinv_ndisk == 1) {
	pdh_metric_t *mp = windows_find_metric(0, 21);
	if (mp) windows_visit_metric(mp, NULL);
    }
    if (extra_filesys) {
	pdh_metric_t *mp120 = windows_find_metric(0, 120);
	pdh_metric_t *mp121 = windows_find_metric(0, 121);
	if (mp120) windows_visit_metric(mp120, windows_collect_callback);
	if (mp121) windows_visit_metric(mp121, windows_collect_callback);
	windows_native_refresh_indom(FILESYS_INDOM, INDOM(pmda->e_domain, FILESYS_INDOM));
    }
    if (extra_network == 1) {
	pdh_metric_t *mp235 = windows_find_metric(0, 235);
	if (mp235) windows_visit_metric(mp235, windows_collect_callback);
	need_parity = 1;
    }

    windows_native_fetch_refresh(pmda->e_domain, extra_memstat, need_parity,
				 need_win_kernel, need_win_service, need_win_subsys);
    if (need_storage)
	windows_storage_fetch_refresh(pmda->e_domain);
    if (need_hardware)
	windows_hardware_fetch_refresh(pmda->e_domain);
    if (need_hyperv)
	windows_hyperv_fetch_refresh(pmda->e_domain);
    if (need_workloads)
	windows_workloads_fetch_refresh(pmda->e_domain);

    for (i = 0; i < NUMINDOMS; i++) {
	/* Do we want to persist this instance domain to disk? */
	if (windows_indom_reset[i] && windows_indom_fixed(i))
	    pmdaCacheOp(INDOM(pmda->e_domain, i), PMDA_CACHE_SAVE);
    }
}

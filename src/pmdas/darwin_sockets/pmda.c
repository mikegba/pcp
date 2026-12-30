/*
 * Darwin (macOS) Per-Socket TCP PMDA (Domain 154)
 *
 * Copyright (c) 2026 Red Hat.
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

#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "pmapi.h"
#include "pmda.h"

#include "indom.h"
#include "domain.h"
#include "cluster.h"
#include "darwin_pcb.h"

static int   _isDSO = 1;
static char *username;

extern pmdaMetric metrictable[];
extern int nmetrics;

static pmdaIndom indomtable[] = {
    { .it_indom = SOCKETS_INDOM },
};

pmInDom
sockets_indom(int serial)
{
    return indomtable[serial].it_indom;
}

static int
sockets_instance(pmInDom indom, int inst, char *name, pmInResult **result, pmdaExt *pmda)
{
    int sts;

    if (indom == sockets_indom(SOCKETS_INDOM)) {
        if ((sts = darwin_sockets_refresh(indom)) < 0)
            return sts;
    }

    return pmdaInstance(indom, inst, name, result, pmda);
}

static int
sockets_fetch(int numpmid, pmID pmidlist[], pmdaResult **resp, pmdaExt *pmda)
{
    int i, sts;
    int need_refresh = 0;

    for (i = 0; i < numpmid; i++) {
        unsigned int cluster = pmID_cluster(pmidlist[i]);
        unsigned int item = pmID_item(pmidlist[i]);
        if (cluster == CLUSTER_SS || (cluster == CLUSTER_GLOBAL && item != 0))
            need_refresh = 1;
    }

    if (need_refresh) {
        if ((sts = darwin_sockets_refresh(sockets_indom(SOCKETS_INDOM))) < 0)
            return sts;
    }

    return pmdaFetch(numpmid, pmidlist, resp, pmda);
}

static int
sockets_fetchCallBack(pmdaMetric *metric, unsigned int inst, pmAtomValue *atom)
{
    unsigned int cluster = pmID_cluster(metric->m_desc.pmid);
    unsigned int item = pmID_item(metric->m_desc.pmid);
    darwin_socket_stats_t *ss = NULL;
    int sts;

    switch (cluster) {
    case CLUSTER_GLOBAL:
        switch (item) {
        case 0: /* network.persocket.filter */
            atom->cp = ss_filter ? ss_filter : "";
            return PMDA_FETCH_STATIC;
        case 1: /* network.persocket.total */
            atom->ul = darwin_sock_total;
            return PMDA_FETCH_STATIC;
        case 2: /* network.persocket.truncated */
            atom->ul = darwin_sock_truncated;
            return PMDA_FETCH_STATIC;
        default:
            return PM_ERR_PMID;
        }

    case CLUSTER_SS:
        sts = pmdaCacheLookup(sockets_indom(SOCKETS_INDOM), inst, NULL, (void **)&ss);
        if (sts != PMDA_CACHE_ACTIVE || ss == NULL)
            return PM_ERR_INST;

        switch (metric->m_desc.type) {
        case PM_TYPE_32:
            atom->l = *(int32_t *)((char *)ss + (uintptr_t)metric->m_user);
            break;
        case PM_TYPE_U32:
            atom->ul = *(uint32_t *)((char *)ss + (uintptr_t)metric->m_user);
            break;
        case PM_TYPE_64:
            atom->ll = *(int64_t *)((char *)ss + (uintptr_t)metric->m_user);
            break;
        case PM_TYPE_U64:
            atom->ull = *(uint64_t *)((char *)ss + (uintptr_t)metric->m_user);
            break;
        case PM_TYPE_FLOAT:
            atom->f = *(float *)((char *)ss + (uintptr_t)metric->m_user);
            break;
        case PM_TYPE_DOUBLE:
            atom->d = *(double *)((char *)ss + (uintptr_t)metric->m_user);
            break;
        case PM_TYPE_STRING:
            atom->cp = (char *)ss + (uintptr_t)metric->m_user;
            break;
        default:
            return PM_ERR_TYPE;
        }
        return PMDA_FETCH_STATIC;

    default:
        return PM_ERR_PMID;
    }
}

/*
 * Restrict allowed filter strings to safe characters (parity with linux_sockets/windows_sockets).
 */
int
sockets_check_filter(const char *string)
{
    const char *p;

    if (!string)
        return 0;
    for (p = string; *p; p++) {
        if (isspace((unsigned char)*p) || isalnum((unsigned char)*p))
            continue;
        if (strchr("()=!<>:.*/-,", *p) != NULL)
            continue;
        return 0;
    }
    return 1;
}

static int
sockets_store(pmdaResult *result, pmdaExt *pmda)
{
    int i, sts = 0;

    (void)pmda;
    for (i = 0; i < result->numpmid; i++) {
        pmValueSet *vsp = result->vset[i];
        pmAtomValue av;
        int item_sts = 0;

        switch (pmID_cluster(vsp->pmid)) {
        case CLUSTER_GLOBAL:
            if (vsp->numval != 1) {
                item_sts = PM_ERR_INST;
            } else {
                unsigned int item = pmID_item(vsp->pmid);
                if (item == 0) {
                    if ((item_sts = pmExtractValue(vsp->valfmt, &vsp->vlist[0],
                        PM_TYPE_STRING, &av, PM_TYPE_STRING)) >= 0) {
                        if (!sockets_check_filter(av.cp)) {
                            item_sts = PM_ERR_BADSTORE;
                            free(av.cp);
                        } else {
                            free(ss_filter);
                            ss_filter = av.cp;
                        }
                    }
                } else if (item == 1 || item == 2) {
                    item_sts = PM_ERR_PERMISSION;
                } else {
                    item_sts = PM_ERR_PMID;
                }
            }
            break;
        case CLUSTER_SS:
            item_sts = PM_ERR_PERMISSION;
            break;
        default:
            item_sts = PM_ERR_PMID;
            break;
        }
        if (item_sts < 0 && sts == 0)
            sts = item_sts;
    }
    return sts;
}

static void
load_filter_config(void)
{
    FILE *fp = NULL;
    int sep = pmPathSeparator();
    char *p;
    char filterpath[MAXPATHLEN];
    char buf[MAXPATHLEN];

    pmsprintf(filterpath, sizeof(filterpath), "%s%csockets%cfilter.conf",
              pmGetConfig("PCP_SYSCONF_DIR"), sep, sep);
    fp = fopen(filterpath, "r");
    if (fp == NULL) {
        pmsprintf(filterpath, sizeof(filterpath), "%s%csockets%cfilter.conf",
                  pmGetConfig("PCP_PMDAS_DIR"), sep, sep);
        fp = fopen(filterpath, "r");
    }
    if (fp != NULL) {
        while (fgets(buf, sizeof(buf), fp) != NULL) {
            char *s = buf;
            while (*s && isspace((unsigned char)*s))
                s++;
            if (*s == '#' || *s == '\0')
                continue;
            if ((p = strrchr(s, '\n')) != NULL)
                *p = '\0';
            if ((p = strrchr(s, '\r')) != NULL)
                *p = '\0';
            if (sockets_check_filter(s)) {
                free(ss_filter);
                ss_filter = strdup(s);
                break;
            }
        }
        fclose(fp);
    }

    if (ss_filter == NULL)
        ss_filter = strdup("state all");
}

static void
resolve_help_path(char *helppath, size_t helppathlen)
{
    int sep = pmPathSeparator();

    pmsprintf(helppath, helppathlen, "%s%csockets%chelp",
              pmGetConfig("PCP_PMDAS_DIR"), sep, sep);
}

void
__PMDA_INIT_CALL
sockets_init(pmdaInterface *dp)
{
    int nindoms = sizeof(indomtable) / sizeof(indomtable[0]);

    if (_isDSO) {
        char helppath[MAXPATHLEN];
        resolve_help_path(helppath, sizeof(helppath));
        pmdaDSO(dp, PMDA_INTERFACE_7, "SOCKETS DSO", helppath);
    } else {
        pmSetProcessIdentity(username);
    }

    if (dp->status != 0)
        return;

    load_filter_config();

    dp->version.seven.instance = sockets_instance;
    dp->version.seven.fetch = sockets_fetch;
    dp->version.seven.store = sockets_store;
    pmdaSetFetchCallBack(dp, sockets_fetchCallBack);

    pmdaSetFlags(dp, PMDA_EXT_FLAG_HASHED);
    pmdaInit(dp, indomtable, nindoms, metrictable, nmetrics);

    pmdaCacheOp(sockets_indom(SOCKETS_INDOM), PMDA_CACHE_LOAD);
    darwin_sockets_refresh(sockets_indom(SOCKETS_INDOM));
}

void
__PMDA_INIT_CALL
darwin_sockets_init(pmdaInterface *dp)
{
    sockets_init(dp);
}

static pmLongOptions longopts[] = {
    PMDA_OPTIONS_HEADER("Options"),
    PMOPT_DEBUG,
    PMDAOPT_DOMAIN,
    PMDAOPT_LOGFILE,
    PMDAOPT_USERNAME,
    PMOPT_HELP,
    PMDA_OPTIONS_END
};

static pmdaOptions opts = {
    .short_options = "D:d:l:U:?",
    .long_options = longopts,
};

int
main(int argc, char **argv)
{
    pmdaInterface dispatch;
    char helppath[MAXPATHLEN];

    _isDSO = 0;
    pmSetProgname(argv[0]);
    pmGetUsername(&username);
    resolve_help_path(helppath, sizeof(helppath));
    pmdaDaemon(&dispatch, PMDA_INTERFACE_7, pmGetProgname(), SOCKETS, "sockets.log", helppath);

    pmdaGetOptions(argc, argv, &opts, &dispatch);
    if (opts.errors) {
        pmdaUsageMessage(&opts);
        exit(1);
    }
    if (opts.username)
        username = opts.username;

    pmdaOpenLog(&dispatch);
    sockets_init(&dispatch);
    pmdaConnect(&dispatch);
    pmdaMain(&dispatch);
    exit(0);
}

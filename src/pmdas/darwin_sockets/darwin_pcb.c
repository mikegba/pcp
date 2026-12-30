/*
 * macOS sysctl("net.inet.tcp.pcblist64") acquisition and pmdaCache refresh
 * for Darwin Sockets PMDA (Domain 154).
 *
 * Uses per-socket heap allocations owned by pmdaCache + pmdaCachePurgeCallback()
 * (matching linux_sockets/ss_refresh.c) so closed ephemeral sockets never leak
 * memory or leave dangling interior pointers inside pmcd.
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

#include <errno.h>
#include <stdlib.h>
#include <string.h>
#ifdef __APPLE__
#include <sys/sysctl.h>
#endif

#include "pmapi.h"
#include "pmda.h"
#include "indom.h"
#include "darwin_pcb.h"

#define DARWIN_PCB_SOFT_LIMIT (10 * 1024 * 1024)

char     *ss_filter = NULL;
uint32_t  darwin_sock_total = 0;
uint32_t  darwin_sock_truncated = 0;

#ifdef __APPLE__
static void
darwin_ss_free(void *p)
{
    free(p);
}
#endif

int
darwin_sockets_refresh(pmInDom indom)
{
#ifndef __APPLE__
    (void)indom;
    return PM_ERR_NYI;
#else
    socket_table_t table;
    void *buf = NULL;
    size_t needed = 0;
    size_t actual = 0;
    int attempt;
    int sts = 0;

    socket_table_init(&table, DARWIN_SOCK_MAX_ACTIVE, DARWIN_SOCK_MAX_LISTEN);

    /*
     * Single-syscall net.inet.tcp.pcblist64 acquisition (public MacOSX.sdk ABI)
     * with bounded retry on ENOMEM if socket count grows between probe and read.
     */
    for (attempt = 0; attempt < 3; attempt++) {
        if (sysctlbyname("net.inet.tcp.pcblist64", NULL, &needed, NULL, 0) != 0) {
            sts = -oserror();
            goto out;
        }
        if (needed == 0) {
            darwin_sock_total = 0;
            darwin_sock_truncated = 0;
            pmdaCacheOp(indom, PMDA_CACHE_INACTIVE);
            pmdaCachePurgeCallback(indom, 600, darwin_ss_free);
            pmdaCacheOp(indom, PMDA_CACHE_SYNC);
            goto out;
        }
        if (needed > DARWIN_PCB_SOFT_LIMIT) {
            pmNotifyErr(LOG_DEBUG,
                        "darwin_sockets_refresh: large pcblist64 buffer (%zu bytes)", needed);
        }
        if (needed > SIZE_MAX - (needed >> 3) - 4096) {
            sts = -ENOMEM;
            goto out;
        }
        actual = needed + (needed >> 3) + 4096;
        free(buf);
        buf = malloc(actual);
        if (!buf) {
            sts = -ENOMEM;
            goto out;
        }
        if (sysctlbyname("net.inet.tcp.pcblist64", buf, &actual, NULL, 0) == 0)
            break;
        if (errno != ENOMEM) {
            sts = -oserror();
            goto out;
        }
    }
    if (attempt >= 3) {
        sts = -ENOMEM;
        goto out;
    }

    if (parse_pcblist64(buf, actual, ss_filter, &table) != 0) {
        sts = -ENOMEM;
        goto out;
    }

    darwin_sock_total = table.total;
    darwin_sock_truncated = table.truncated;

    /* Invalidate stale instances, update/allocate per-socket cache records, then purge expired */
    pmdaCacheOp(indom, PMDA_CACHE_INACTIVE);
    for (size_t i = 0; i < table.count; i++) {
        darwin_socket_stats_t *st = &table.entries[i];
        darwin_socket_stats_t *cached = NULL;
        int inst = PM_IN_NULL;
        int lkup = pmdaCacheLookupName(indom, st->instname, &inst, (void **)&cached);

        if (lkup < 0 || cached == NULL) {
            cached = (darwin_socket_stats_t *)calloc(1, sizeof(darwin_socket_stats_t));
            if (cached == NULL) {
                sts = -ENOMEM;
                break;
            }
        }
        *cached = *st;
        if ((lkup = pmdaCacheStore(indom, PMDA_CACHE_ADD, cached->instname, (void *)cached)) < 0) {
            pmNotifyErr(LOG_WARNING, "darwin_sockets: pmdaCacheStore(%s) failed: %s",
                        cached->instname, pmErrStr(lkup));
        }
    }

    pmdaCachePurgeCallback(indom, 600, darwin_ss_free);
    pmdaCacheOp(indom, PMDA_CACHE_SYNC);

out:
    free(buf);
    socket_table_free(&table);
    return sts;
#endif
}

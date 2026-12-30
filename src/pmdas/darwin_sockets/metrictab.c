/*
 * Canonical Domain 154 (SOCKETS) metric table for Darwin Sockets PMDA.
 * 1-to-1 PMID, type, semantics, and units parity with linux_sockets & windows_sockets.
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
#include <stddef.h>
#include "pmapi.h"
#include "pmda.h"

#include "indom.h"
#include "domain.h"
#include "cluster.h"
#include "darwin_pcb.h"

#define SOCK_OFFSET(field) ((void *)(uintptr_t)offsetof(darwin_socket_stats_t, field))

pmdaMetric metrictable[] = {
    /* CLUSTER_GLOBAL (0) */
    { /* network.persocket.filter */
        .m_user = &ss_filter,
        .m_desc = { PMDA_PMID(CLUSTER_GLOBAL, 0),
            PM_TYPE_STRING, PM_INDOM_NULL, PM_SEM_DISCRETE,
            PMDA_PMUNITS(0,0,0,0,0,0) }},

    { /* network.persocket.total */
        .m_user = &darwin_sock_total,
        .m_desc = { PMDA_PMID(CLUSTER_GLOBAL, 1),
            PM_TYPE_U32, PM_INDOM_NULL, PM_SEM_INSTANT,
            PMDA_PMUNITS(0,0,1,0,0,PM_COUNT_ONE) }},

    { /* network.persocket.truncated */
        .m_user = &darwin_sock_truncated,
        .m_desc = { PMDA_PMID(CLUSTER_GLOBAL, 2),
            PM_TYPE_U32, PM_INDOM_NULL, PM_SEM_INSTANT,
            PMDA_PMUNITS(0,0,1,0,0,PM_COUNT_ONE) }},

    /* CLUSTER_SS (1) — per-socket TCP telemetry (SOCKETS_INDOM) */
    { /* network.persocket.netid */
        .m_user = SOCK_OFFSET(netid),
        .m_desc = { PMDA_PMID(CLUSTER_SS, 0),
            PM_TYPE_STRING, SOCKETS_INDOM, PM_SEM_DISCRETE,
            PMDA_PMUNITS(0,0,0,0,0,0) }},

    { /* network.persocket.state */
        .m_user = SOCK_OFFSET(state),
        .m_desc = { PMDA_PMID(CLUSTER_SS, 1),
            PM_TYPE_STRING, SOCKETS_INDOM, PM_SEM_DISCRETE,
            PMDA_PMUNITS(0,0,0,0,0,0) }},

    { /* network.persocket.recvq */
        .m_user = SOCK_OFFSET(recvq),
        .m_desc = { PMDA_PMID(CLUSTER_SS, 2),
            PM_TYPE_32, SOCKETS_INDOM, PM_SEM_INSTANT,
            PMDA_PMUNITS(0,0,1,0,0,PM_COUNT_ONE) }},

    { /* network.persocket.sendq */
        .m_user = SOCK_OFFSET(sendq),
        .m_desc = { PMDA_PMID(CLUSTER_SS, 3),
            PM_TYPE_32, SOCKETS_INDOM, PM_SEM_INSTANT,
            PMDA_PMUNITS(0,0,1,0,0,PM_COUNT_ONE) }},

    { /* network.persocket.src */
        .m_user = SOCK_OFFSET(src),
        .m_desc = { PMDA_PMID(CLUSTER_SS, 4),
            PM_TYPE_STRING, SOCKETS_INDOM, PM_SEM_DISCRETE,
            PMDA_PMUNITS(0,0,0,0,0,0) }},

    { /* network.persocket.dst */
        .m_user = SOCK_OFFSET(dst),
        .m_desc = { PMDA_PMID(CLUSTER_SS, 5),
            PM_TYPE_STRING, SOCKETS_INDOM, PM_SEM_DISCRETE,
            PMDA_PMUNITS(0,0,0,0,0,0) }},

    { /* network.persocket.pid */
        .m_user = SOCK_OFFSET(pid),
        .m_desc = { PMDA_PMID(CLUSTER_SS, 7),
            PM_TYPE_U32, SOCKETS_INDOM, PM_SEM_DISCRETE,
            PMDA_PMUNITS(0,0,0,0,0,0) }},

    { /* network.persocket.uid */
        .m_user = SOCK_OFFSET(uid),
        .m_desc = { PMDA_PMID(CLUSTER_SS, 8),
            PM_TYPE_U32, SOCKETS_INDOM, PM_SEM_DISCRETE,
            PMDA_PMUNITS(0,0,0,0,0,0) }},

    { /* network.persocket.cwnd */
        .m_user = SOCK_OFFSET(cwnd),
        .m_desc = { PMDA_PMID(CLUSTER_SS, 21),
            PM_TYPE_U32, SOCKETS_INDOM, PM_SEM_DISCRETE,
            PMDA_PMUNITS(0,0,1,0,0,PM_COUNT_ONE) }},

    { /* network.persocket.rto */
        .m_user = SOCK_OFFSET(rto),
        .m_desc = { PMDA_PMID(CLUSTER_SS, 26),
            PM_TYPE_DOUBLE, SOCKETS_INDOM, PM_SEM_INSTANT,
            PMDA_PMUNITS(0,1,0,0,PM_TIME_MSEC,0) }},

    { /* network.persocket.backoff */
        .m_user = SOCK_OFFSET(backoff),
        .m_desc = { PMDA_PMID(CLUSTER_SS, 27),
            PM_TYPE_32, SOCKETS_INDOM, PM_SEM_INSTANT,
            PMDA_PMUNITS(0,0,1,0,0,PM_COUNT_ONE) }},

    { /* network.persocket.round_trip.rtt */
        .m_user = SOCK_OFFSET(rtt),
        .m_desc = { PMDA_PMID(CLUSTER_SS, 91),
            PM_TYPE_DOUBLE, SOCKETS_INDOM, PM_SEM_INSTANT,
            PMDA_PMUNITS(0,1,0,0,PM_TIME_MSEC,0) }},

    { /* network.persocket.round_trip.rttvar */
        .m_user = SOCK_OFFSET(rttvar),
        .m_desc = { PMDA_PMID(CLUSTER_SS, 92),
            PM_TYPE_DOUBLE, SOCKETS_INDOM, PM_SEM_INSTANT,
            PMDA_PMUNITS(0,1,0,0,PM_TIME_MSEC,0) }},
};

int nmetrics = sizeof(metrictable) / sizeof(metrictable[0]);

/*
 * TCP protocol statistics
 * Copyright (c) 2026 Red Hat, Paul Smith.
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
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <sys/sysctl.h>
#include <netinet/in.h>
#include <netinet/tcp_var.h>
#include <netinet/tcp_fsm.h>
#include "pmapi.h"
#include "pmda.h"
#include "tcp.h"
#include "tcpconn.h"

int
refresh_tcp(tcpstats_t *tcp)
{
	size_t size = sizeof(tcp->stats);
	int disabled = 0;
	size_t dsize = sizeof(disabled);
	const size_t min_required =
	    offsetof(struct tcpstat, tcps_sndctrl) + sizeof(tcp->stats.tcps_sndctrl);

	if (sysctlbyname("net.inet.tcp.disable_access_to_stats",
			 &disabled, &dsize, NULL, 0) == 0 && disabled != 0) {
		tcp->stats_disabled = 1;
		return 0;
	}
	tcp->stats_disabled = 0;
	memset(&tcp->stats, 0, sizeof(tcp->stats));

	if (sysctlbyname("net.inet.tcp.stats", &tcp->stats, &size, NULL, 0) == -1) {
		if (errno == ENOMEM) {
			/* Running kernel struct tcpstat grew beyond build SDK size */
			size_t ksize = 0;
			void *kbuf;

			if (sysctlbyname("net.inet.tcp.stats", NULL, &ksize, NULL, 0) == -1 ||
			    ksize == 0)
				return -oserror();
			if ((kbuf = malloc(ksize)) == NULL)
				return -ENOMEM;
			if (sysctlbyname("net.inet.tcp.stats", kbuf, &ksize, NULL, 0) == -1) {
				int err = -oserror();
				free(kbuf);
				return err;
			}
			size = ksize < sizeof(tcp->stats) ? ksize : sizeof(tcp->stats);
			memcpy(&tcp->stats, kbuf, size);
			free(kbuf);
		} else {
			return -oserror();
		}
	}

	if (size < min_required) {
		tcp->stats_disabled = 1;
		return 0;
	}

	/* Copy u_int32_t kernel fields into explicit uint64_t shadows (avoids 32-vs-64 bleed) */
	tcp->connattempt   = (uint64_t)tcp->stats.tcps_connattempt;
	tcp->accepts       = (uint64_t)tcp->stats.tcps_accepts;
	tcp->conndrops     = (uint64_t)tcp->stats.tcps_conndrops;
	tcp->drops         = (uint64_t)tcp->stats.tcps_drops;
	tcp->rcvtotal      = (uint64_t)tcp->stats.tcps_rcvtotal;
	tcp->sndtotal      = (uint64_t)tcp->stats.tcps_sndtotal;
	tcp->sndrexmitpack = (uint64_t)tcp->stats.tcps_sndrexmitpack;
	tcp->rcvbadsum     = (uint64_t)tcp->stats.tcps_rcvbadsum;
	tcp->rcvbadoff     = (uint64_t)tcp->stats.tcps_rcvbadoff;
	tcp->rcvshort      = (uint64_t)tcp->stats.tcps_rcvshort;
	tcp->rcvmemdrop    = (uint64_t)tcp->stats.tcps_rcvmemdrop;
	tcp->sndctrl       = (uint64_t)tcp->stats.tcps_sndctrl;

	return 0;
}

int
fetch_tcp(unsigned int item, pmAtomValue *atom)
{
	extern tcpstats_t mach_tcp;
	extern int mach_tcp_error;
	extern tcpconn_stats_t mach_tcpconn;
	extern int mach_tcpconn_error;

	/* Items that do not depend on net.inet.tcp.stats */
	switch (item) {
	case 172: /* network.tcp.currestab */
		if (mach_tcpconn_error)
			return mach_tcpconn_error;
		/* Current established connections from tcpconn state (refreshed alongside CLUSTER_TCP) */
		atom->ul = mach_tcpconn.state[TCPS_ESTABLISHED];
		return 1;
	case 179: /* network.tcp.rtoalgorithm */
		/* Van Jacobson's algorithm = 4 (matches Linux) */
		atom->ul = 4;
		return 1;
	case 180: /* network.tcp.rtomin */
		/* Minimum RTO in milliseconds */
		atom->ul = 200;
		return 1;
	case 181: /* network.tcp.rtomax */
		/* Maximum RTO in milliseconds */
		atom->ul = 64000;
		return 1;
	case 182: /* network.tcp.maxconn */
		/* No fixed connection limit, -1 indicates dynamic */
		atom->l = -1;
		return 1;
	}

	if (mach_tcp_error)
		return mach_tcp_error;

	/* Honest PMDA_FETCH_NOVALUES when macOS disables tcpstat access (no fake zeros) */
	if (mach_tcp.stats_disabled)
		return PMDA_FETCH_NOVALUES;

	switch (item) {
	case 168: /* network.tcp.activeopens */
		atom->ull = mach_tcp.connattempt;
		return 1;
	case 169: /* network.tcp.passiveopens */
		atom->ull = mach_tcp.accepts;
		return 1;
	case 170: /* network.tcp.attemptfails */
		atom->ull = mach_tcp.conndrops;
		return 1;
	case 171: /* network.tcp.estabresets */
		atom->ull = mach_tcp.drops;
		return 1;
	case 173: /* network.tcp.insegs */
		atom->ull = mach_tcp.rcvtotal;
		return 1;
	case 174: /* network.tcp.outsegs */
		atom->ull = mach_tcp.sndtotal;
		return 1;
	case 175: /* network.tcp.retranssegs */
		atom->ull = mach_tcp.sndrexmitpack;
		return 1;
	case 176: /* network.tcp.inerrs.total */
		/* Aggregate of all TCP input errors (items 183-186 provide granular breakdown) */
		atom->ull = mach_tcp.rcvbadsum +
			    mach_tcp.rcvbadoff +
			    mach_tcp.rcvshort +
			    mach_tcp.rcvmemdrop;
		return 1;
	case 177: /* network.tcp.outrsts */
		/* XNU tcpstat has no standalone RST counter; reports tcps_sndctrl (all control segments) */
		atom->ull = mach_tcp.sndctrl;
		return 1;
	case 178: /* network.tcp.incsumerrors */
	case 183: /* network.tcp.inerrs.badsum */
		atom->ull = mach_tcp.rcvbadsum;
		return 1;
	case 184: /* network.tcp.inerrs.badoff */
		atom->ull = mach_tcp.rcvbadoff;
		return 1;
	case 185: /* network.tcp.inerrs.short */
		atom->ull = mach_tcp.rcvshort;
		return 1;
	case 186: /* network.tcp.inerrs.memdrop */
		atom->ull = mach_tcp.rcvmemdrop;
		return 1;
	}
	return PM_ERR_PMID;
}

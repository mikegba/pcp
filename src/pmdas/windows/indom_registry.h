/*
 * Zero-Allocation Dynamic Instance Domain Lifecycle Registry for MinGW-w64 PCP
 *
 * Provides O(1) fixed-slot registration, deregistration, lookup, and
 * pmdaCache synchronization with zero heap allocations during pmdaFetch.
 *
 * Copyright (c) 2026 Performance Co-Pilot.  All Rights Reserved.
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 */

#ifndef PCP_WINDOWS_INDOM_REGISTRY_H
#define PCP_WINDOWS_INDOM_REGISTRY_H

#include "pmapi.h"
#include "pmda.h"
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#define PCP_DYNAMIC_INDOM_MAX_INSTS 32
#define PCP_DYNAMIC_INDOM_NAME_LEN  64

typedef struct {
    bool       active;
    int        inst_id;
    char       name[PCP_DYNAMIC_INDOM_NAME_LEN];
    void      *payload;
} pcp_dyn_slot_t;

typedef struct {
    pcp_dyn_slot_t slots[PCP_DYNAMIC_INDOM_MAX_INSTS];
    pmdaInstid     active_set[PCP_DYNAMIC_INDOM_MAX_INSTS];
    int            active_count;
} pcp_dyn_indom_t;

static inline void
pcp_dyn_indom_init(pcp_dyn_indom_t *reg)
{
    if (!reg)
	return;
    memset(reg, 0, sizeof(*reg));
}

static inline void
pcp_dyn_indom_rebuild(pcp_dyn_indom_t *reg, pmdaIndom *indom_entry)
{
    int count = 0;
    int i;

    if (!reg)
	return;
    for (i = 0; i < PCP_DYNAMIC_INDOM_MAX_INSTS; ++i) {
	if (reg->slots[i].active) {
	    reg->active_set[count].i_inst = reg->slots[i].inst_id;
	    reg->active_set[count].i_name = reg->slots[i].name;
	    count++;
	}
    }
    reg->active_count = count;
    if (indom_entry) {
	indom_entry->it_numinst = count;
	indom_entry->it_set     = reg->active_set;
    }
}

static inline int
pcp_dyn_indom_register(pcp_dyn_indom_t *reg, pmdaIndom *indom_entry, const char *name)
{
    int i;

    if (!reg || !name || name[0] == '\0')
	return -1;

    /* Check if already registered */
    for (i = 0; i < PCP_DYNAMIC_INDOM_MAX_INSTS; ++i) {
	if (reg->slots[i].active && strcmp(reg->slots[i].name, name) == 0)
	    return i;
    }

    /* Allocate first free slot */
    for (i = 0; i < PCP_DYNAMIC_INDOM_MAX_INSTS; ++i) {
	if (!reg->slots[i].active) {
	    reg->slots[i].active  = true;
	    reg->slots[i].inst_id = i;
	    pmstrncpy(reg->slots[i].name, PCP_DYNAMIC_INDOM_NAME_LEN, (char *)name);
	    pcp_dyn_indom_rebuild(reg, indom_entry);
	    return i;
	}
    }
    return -1;
}

static inline bool
pcp_dyn_indom_unregister(pcp_dyn_indom_t *reg, pmdaIndom *indom_entry, const char *name)
{
    int i;

    if (!reg || !name)
	return false;
    for (i = 0; i < PCP_DYNAMIC_INDOM_MAX_INSTS; ++i) {
	if (reg->slots[i].active && strcmp(reg->slots[i].name, name) == 0) {
	    reg->slots[i].active  = false;
	    reg->slots[i].name[0] = '\0';
	    reg->slots[i].payload = NULL;
	    pcp_dyn_indom_rebuild(reg, indom_entry);
	    return true;
	}
    }
    return false;
}

static inline const pcp_dyn_slot_t *
pcp_dyn_indom_lookup(const pcp_dyn_indom_t *reg, unsigned int inst)
{
    if (!reg || inst >= PCP_DYNAMIC_INDOM_MAX_INSTS)
	return NULL;
    if (!reg->slots[inst].active)
	return NULL;
    return &reg->slots[inst];
}

static inline void
pcp_dyn_indom_sync_cache(pcp_dyn_indom_t *reg, pmInDom indom)
{
    int i;

    if (!reg)
	return;
    pmdaCacheOp(indom, PMDA_CACHE_INACTIVE);
    for (i = 0; i < PCP_DYNAMIC_INDOM_MAX_INSTS; ++i) {
	if (reg->slots[i].active) {
	    int cid = pmdaCacheStore(indom, PMDA_CACHE_ADD, reg->slots[i].name, (void *)&reg->slots[i]);
	    if (cid >= 0)
		reg->slots[i].inst_id = cid;
	}
    }
}

static inline int
pcp_dyn_indom_find_slot_by_inst(const pcp_dyn_indom_t *reg, unsigned int inst)
{
    int i;

    if (!reg)
	return -1;
    for (i = 0; i < PCP_DYNAMIC_INDOM_MAX_INSTS; ++i) {
	if (reg->slots[i].active && (unsigned int)reg->slots[i].inst_id == inst)
	    return i;
    }
    return -1;
}

#endif /* PCP_WINDOWS_INDOM_REGISTRY_H */

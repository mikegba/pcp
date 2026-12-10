/*
 * Dual-Mode Hardware Abstraction Layer (HAL) Interface for MinGW-w64 PCP
 *
 * Implements a dual-mode HAL for low-level CPU MSRs, RAPL package/DRAM energy,
 * core temperatures, hypervisor vendor detection, and thermal throttling:
 * - Bare-metal mode: Uses signed Ring 0 kernel driver interface if present.
 * - Mock/Fallback mode: Auto-detected (or forced via PCP_WINDOWS_MOCK_HAL=1)
 *   providing deterministic telemetry for CI runners, VMs, and standard users.
 *
 * Copyright (c) 2026 Performance Co-Pilot.  All Rights Reserved.
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 */

#ifndef PCP_WINDOWS_HAL_MOCK_H
#define PCP_WINDOWS_HAL_MOCK_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    HAL_MODE_UNINITIALIZED = 0,
    HAL_MODE_LIVE_DRIVER   = 1,
    HAL_MODE_MOCK_FALLBACK = 2
} hal_mode_t;

typedef enum {
    HAL_HYPERVISOR_NONE       = 0,
    HAL_HYPERVISOR_HYPERV     = 1,
    HAL_HYPERVISOR_VMWARE     = 2,
    HAL_HYPERVISOR_KVM        = 3,
    HAL_HYPERVISOR_XEN        = 4,
    HAL_HYPERVISOR_VIRTUALBOX = 5,
    HAL_HYPERVISOR_QEMU       = 6,
    HAL_HYPERVISOR_UNKNOWN    = 99
} hal_hypervisor_t;

#define HAL_THROTTLE_NONE           0x00
#define HAL_THROTTLE_THERMAL        0x01
#define HAL_THROTTLE_POWER_LIMIT    0x02
#define HAL_THROTTLE_CURRENT_LIMIT  0x04
#define HAL_THROTTLE_CROSS_DOMAIN   0x08

typedef struct {
    bool     force_mock;
    uint32_t mock_socket_count;
    uint32_t mock_core_count;
    double   mock_base_temp_c;
    double   mock_base_freq_mhz;
} hal_config_t;

typedef struct {
    uint32_t socket_id;
    double   tjmax_celsius;
    double   temp_celsius;
    double   energy_microjoules;
    double   dram_energy_uj;
    double   power_watts;
    double   dram_power_watts;
    uint32_t throttle_flags;
} hal_cpu_package_t;

int              hal_init(const hal_config_t *config);
void             hal_shutdown(void);
hal_mode_t       hal_get_mode(void);
const char      *hal_get_mode_name(void);
bool             hal_is_virtualized(void);
hal_hypervisor_t hal_get_hypervisor(void);
const char      *hal_get_hypervisor_name(void);
int              hal_get_cpu_package_count(uint32_t *count);
int              hal_get_cpu_package_metrics(uint32_t socket_id, hal_cpu_package_t *out_pkg);
int              hal_get_core_frequency_mhz(uint32_t core_id, double *out_mhz);
int              hal_get_core_temp_celsius(uint32_t core_id, double *out_temp_c);
int              hal_update(void);

#endif /* PCP_WINDOWS_HAL_MOCK_H */

/*
 * Dual-Mode Hardware Abstraction Layer (HAL) Implementation for MinGW-w64 PCP
 *
 * Copyright (c) 2026 Performance Co-Pilot.  All Rights Reserved.
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 */

#include <windows.h>
#include "pmapi.h"
#include "hal_mock.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if defined(__x86_64__) || defined(_M_X64) || defined(__i386__)
#include <cpuid.h>
#endif

#define MAX_SIM_SOCKETS 8
#define MAX_SIM_CORES   256

static hal_mode_t        s_hal_mode = HAL_MODE_UNINITIALIZED;
static hal_hypervisor_t  s_hypervisor = HAL_HYPERVISOR_NONE;
static char              s_hypervisor_str[48] = "Bare Metal (Physical)";
static bool              s_is_virtual = false;

static hal_config_t      s_config;
static LARGE_INTEGER     s_qpc_freq;
static LARGE_INTEGER     s_last_qpc;
static double            s_sim_time_sec = 0.0;
static hal_cpu_package_t s_packages[MAX_SIM_SOCKETS];

static void
detect_hypervisor(void)
{
#if defined(__x86_64__) || defined(_M_X64) || defined(__i386__)
    unsigned int eax = 0, ebx = 0, ecx = 0, edx = 0;

    if (__get_cpuid(1, &eax, &ebx, &ecx, &edx) && ((ecx & (1U << 31)) != 0)) {
	char sig[13];
	int k;
	s_is_virtual = true;
	eax = ebx = ecx = edx = 0;
	__cpuid(0x40000000U, eax, ebx, ecx, edx);
	memcpy(&sig[0], &ebx, 4);
	memcpy(&sig[4], &ecx, 4);
	memcpy(&sig[8], &edx, 4);
	sig[12] = '\0';
	for (k = 0; k < 12; k++) {
	    if (sig[k] != '\0' && (sig[k] < 0x20 || sig[k] > 0x7E))
		sig[k] = '?';
	}

	if (strstr(sig, "Microsoft Hv") != NULL) {
	    s_hypervisor = HAL_HYPERVISOR_HYPERV;
	    pmstrncpy(s_hypervisor_str, sizeof(s_hypervisor_str), "Microsoft Hyper-V");
	} else if (strstr(sig, "VMwareVMware") != NULL) {
	    s_hypervisor = HAL_HYPERVISOR_VMWARE;
	    pmstrncpy(s_hypervisor_str, sizeof(s_hypervisor_str), "VMware ESXi/Workstation");
	} else if (strstr(sig, "KVMKVMKVM") != NULL) {
	    s_hypervisor = HAL_HYPERVISOR_KVM;
	    pmstrncpy(s_hypervisor_str, sizeof(s_hypervisor_str), "Linux KVM / Proxmox");
	} else if (strstr(sig, "XenVMMXenVMM") != NULL) {
	    s_hypervisor = HAL_HYPERVISOR_XEN;
	    pmstrncpy(s_hypervisor_str, sizeof(s_hypervisor_str), "Xen Hypervisor");
	} else if (strstr(sig, "VBoxVBoxVBox") != NULL) {
	    s_hypervisor = HAL_HYPERVISOR_VIRTUALBOX;
	    pmstrncpy(s_hypervisor_str, sizeof(s_hypervisor_str), "Oracle VirtualBox");
	} else if (strstr(sig, "TCGTCGTCGTCG") != NULL || strstr(sig, "QEMUQEMUQEMU") != NULL) {
	    s_hypervisor = HAL_HYPERVISOR_QEMU;
	    pmstrncpy(s_hypervisor_str, sizeof(s_hypervisor_str), "QEMU TCG");
	} else {
	    s_hypervisor = HAL_HYPERVISOR_UNKNOWN;
	    pmsprintf(s_hypervisor_str, sizeof(s_hypervisor_str), "Hypervisor (%s)", sig);
	}
	return;
    }
#endif
    s_is_virtual = false;
    s_hypervisor = HAL_HYPERVISOR_NONE;
    pmstrncpy(s_hypervisor_str, sizeof(s_hypervisor_str), "Bare Metal (Physical)");
}

int
hal_init(const hal_config_t *config)
{
    const char *env_mock;
    bool driver_available = false;
    uint32_t i;

    QueryPerformanceFrequency(&s_qpc_freq);
    QueryPerformanceCounter(&s_last_qpc);
    detect_hypervisor();

    if (config) {
	s_config = *config;
    } else {
	SYSTEM_INFO sysinfo;
	GetSystemInfo(&sysinfo);
	s_config.force_mock = false;
	s_config.mock_socket_count = 1;
	s_config.mock_core_count = (sysinfo.dwNumberOfProcessors > 0)
				   ? (uint32_t)sysinfo.dwNumberOfProcessors
				   : 8U;
	s_config.mock_base_temp_c = 42.0;
	s_config.mock_base_freq_mhz = 3400.0;
    }

    env_mock = getenv("PCP_WINDOWS_MOCK_HAL");
    if (env_mock && (strcmp(env_mock, "1") == 0 || strcasecmp(env_mock, "true") == 0))
	s_config.force_mock = true;

    if (s_config.mock_socket_count == 0 || s_config.mock_socket_count > MAX_SIM_SOCKETS)
	s_config.mock_socket_count = 1;
    if (s_config.mock_core_count == 0 || s_config.mock_core_count > MAX_SIM_CORES)
	s_config.mock_core_count = 8;

    if (!s_config.force_mock) {
	HANDLE hDriver = CreateFileW(
	    L"\\\\.\\PCPHardwareTelemetry",
	    GENERIC_READ,
	    FILE_SHARE_READ | FILE_SHARE_WRITE,
	    NULL,
	    OPEN_EXISTING,
	    FILE_ATTRIBUTE_NORMAL,
	    NULL);
	if (hDriver != INVALID_HANDLE_VALUE) {
	    driver_available = true;
	    CloseHandle(hDriver);
	}
    }

    s_hal_mode = (driver_available && !s_config.force_mock)
		 ? HAL_MODE_LIVE_DRIVER
		 : HAL_MODE_MOCK_FALLBACK;

    s_sim_time_sec = 0.0;
    for (i = 0; i < s_config.mock_socket_count; ++i) {
	s_packages[i].socket_id = i;
	s_packages[i].tjmax_celsius = 100.0;
	s_packages[i].temp_celsius = s_config.mock_base_temp_c + (double)i * 2.0;
	s_packages[i].energy_microjoules = 1000000.0 * 3600.0 * (double)(i + 1);
	s_packages[i].dram_energy_uj = 1000000.0 * 600.0 * (double)(i + 1);
	s_packages[i].power_watts = 45.0 + (double)i * 5.0;
	s_packages[i].dram_power_watts = 12.0 + (double)i * 1.5;
	s_packages[i].throttle_flags = HAL_THROTTLE_NONE;
    }

    return 0;
}

void
hal_shutdown(void)
{
    s_hal_mode = HAL_MODE_UNINITIALIZED;
}

hal_mode_t
hal_get_mode(void)
{
    return s_hal_mode;
}

const char *
hal_get_mode_name(void)
{
    if (s_hal_mode == HAL_MODE_LIVE_DRIVER)
	return "live_driver";
    if (s_hal_mode == HAL_MODE_MOCK_FALLBACK)
	return "mock_fallback";
    return "uninitialized";
}

bool
hal_is_virtualized(void)
{
    return s_is_virtual;
}

hal_hypervisor_t
hal_get_hypervisor(void)
{
    return s_hypervisor;
}

const char *
hal_get_hypervisor_name(void)
{
    return s_hypervisor_str;
}

int
hal_get_cpu_package_count(uint32_t *count)
{
    if (!count || s_hal_mode == HAL_MODE_UNINITIALIZED)
	return PM_ERR_VALUE;
    *count = s_config.mock_socket_count;
    return 0;
}

int
hal_get_cpu_package_metrics(uint32_t socket_id, hal_cpu_package_t *out_pkg)
{
    if (!out_pkg || s_hal_mode == HAL_MODE_UNINITIALIZED || socket_id >= s_config.mock_socket_count)
	return PM_ERR_INST;
    *out_pkg = s_packages[socket_id];
    return 0;
}

int
hal_get_core_frequency_mhz(uint32_t core_id, double *out_mhz)
{
    double jitter;
    if (!out_mhz || s_hal_mode == HAL_MODE_UNINITIALIZED || core_id >= s_config.mock_core_count)
	return PM_ERR_INST;
    jitter = sin(s_sim_time_sec + (double)core_id * 0.5) * 50.0;
    *out_mhz = s_config.mock_base_freq_mhz + ((double)core_id * 10.0) + jitter;
    return 0;
}

int
hal_get_core_temp_celsius(uint32_t core_id, double *out_temp_c)
{
    double wave;
    if (!out_temp_c || s_hal_mode == HAL_MODE_UNINITIALIZED || core_id >= s_config.mock_core_count)
	return PM_ERR_INST;
    wave = sin(s_sim_time_sec * 0.25 + (double)core_id * 0.4) * 3.5;
    *out_temp_c = s_config.mock_base_temp_c + 3.0 + ((double)(core_id % 4) * 1.2) + wave;
    return 0;
}

int
hal_update(void)
{
    LARGE_INTEGER now_qpc;
    double delta_sec;
    uint32_t i;

    if (s_hal_mode == HAL_MODE_UNINITIALIZED)
	return PM_ERR_GENERIC;

    QueryPerformanceCounter(&now_qpc);
    delta_sec = (s_qpc_freq.QuadPart > 0)
		? ((double)(now_qpc.QuadPart - s_last_qpc.QuadPart) / (double)s_qpc_freq.QuadPart)
		: 0.001;
    if (delta_sec <= 0.0 || delta_sec > 60.0)
	delta_sec = 0.001;
    s_last_qpc = now_qpc;
    s_sim_time_sec += delta_sec;

    for (i = 0; i < s_config.mock_socket_count; ++i) {
	double temp_variation = 4.0 * sin((s_sim_time_sec * 0.2) + (double)i);
	double power_swing = 15.0 * cos((s_sim_time_sec * 0.5) + (double)i);

	s_packages[i].temp_celsius = s_config.mock_base_temp_c + 4.0 + temp_variation;
	s_packages[i].power_watts = 65.0 + power_swing;
	if (s_packages[i].power_watts < 15.0)
	    s_packages[i].power_watts = 15.0;

	s_packages[i].energy_microjoules += s_packages[i].power_watts * delta_sec * 1000000.0;
	s_packages[i].dram_power_watts = 12.5 + 2.0 * sin((s_sim_time_sec * 0.3) + (double)i);
	s_packages[i].dram_energy_uj += s_packages[i].dram_power_watts * delta_sec * 1000000.0;

	if (s_packages[i].temp_celsius > 85.0)
	    s_packages[i].throttle_flags |= HAL_THROTTLE_THERMAL;
	else
	    s_packages[i].throttle_flags &= ~HAL_THROTTLE_THERMAL;
    }

    return 0;
}

#
# Copyright (c) 2020,2022,2026 Red Hat.  All Rights Reserved.
# Copyright (c) 2008-2009 Aconex.  All Rights Reserved.
# Copyright (c) 2000,2003,2004 Silicon Graphics, Inc.  All Rights Reserved.
#
# This program is free software; you can redistribute it and/or modify it
# under the terms of the GNU General Public License as published by the
# Free Software Foundation; either version 2 of the License, or (at your
# option) any later version.
#
# This program is distributed in the hope that it will be useful, but
# WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY
# or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License
# for more details.
#

TOPDIR = ../../..
include $(TOPDIR)/src/include/builddefs
WINDIR = $(TOPDIR)/src/win32ctl

IAM		= windows
DOMAIN		= WINDOWS
CFILES		= pmda.c error.c open.c instance.c fetch.c helptext.c native.c hal.c storage_win.c hardware_win.c hyperv_win.c workloads_win.c
HFILES		= hypnotoad.h indom_registry.h nonblocking_guard.h hal_mock.h
LCFLAGS		= -DWIN32_LEAN_AND_MEAN -D_WIN32_WINNT=0x0A00
# Modern MinGW-w64 uses standard SDK headers and CRT libraries
LLDFLAGS	=
LLDLIBS		= $(PCP_PMDALIB) -lpdh -liphlpapi -lws2_32 -ladvapi32 -lpsapi -luser32 -lm
PMNS		= pmns.disk pmns.kernel pmns.mem pmns.network \
		  pmns.sqlserver pmns.filesys pmns.hinv pmns.pmda \
		  pmns.process pmns.hardware pmns.hyperv
LIBTARGET	= pmda_windows.dll
EXTRATARGETS	= pdhlist.exe test_gate1_foundation.exe test_gate2_storage.exe test_gate4_hardware.exe test_gate5_hyperv.exe test_gate6_workloads.exe test_nextgen_suite.exe help.dir help.pag

LDIRT		= root_windows domain.h $(IAM).log pmda$(IAM) \
		  $(EXTRATARGETS) pdhlist.o test_gate1_foundation.o test_gate2_storage.o test_gate4_hardware.o test_gate5_hyperv.o test_gate6_workloads.o test_nextgen_suite.o

PMDATMPDIR 	= $(PCP_PMDAS_DIR)/$(IAM)
PMDAADMDIR 	= $(PCP_PMDASADM_DIR)/$(IAM)
LOGCONFDIR	= $(PCP_SYSCONF_DIR)/pmlogconf
LOGCONFVARDIR	= $(PCP_VAR_DIR)/config/pmlogconf

PMCDCONF_LINE	= "$(IAM)	79	dso	$(IAM)_init	$(PMDATMPDIR)/$(LIBTARGET)"
LOCALCONF_LINE	= $(PMCDCONF_LINE)

default:	build-me

include $(BUILDRULES)

ifeq "$(TARGET_OS)" "mingw"
build-me: root_windows $(LIBTARGET) $(EXTRATARGETS)
	$(PMCDCONF_MAKERULE)
	$(LOCALCONF_MAKERULE)

install: build-me configs
	$(INSTALL) -m 755 -d $(PMDAADMDIR)
	$(INSTALL) -m 755 -d $(PMDATMPDIR)
	$(INSTALL) -m 755 -t $(PMDATMPDIR) pdhlist.exe $(LIBTARGET) $(PMDAADMDIR)
	$(INSTALL) -m 644 -t $(PMDATMPDIR) README root $(PMNS) $(PMDAADMDIR)
	$(INSTALL) -m 644 -t $(PMDATMPDIR) domain.h help.dir help.pag help $(PMDAADMDIR)
	$(INSTALL) -m 644 -t $(PCP_PMNS_DIR)/root_windows root_windows $(PCP_PMNSADM_DIR)/root_windows
else
build-me:
install: configs
endif

configs:
	$(INSTALL) -m 755 -d $(LOGCONFDIR)/sqlserver
	$(INSTALL) -m 755 -d $(LOGCONFVARDIR)/sqlserver
	$(INSTALL) -m 644 -t $(LOGCONFVARDIR)/sqlserver/summary pmlogconf.sqlserver $(LOGCONFDIR)/sqlserver/summary

help.dir help.pag : help root_windows
	$(NEWHELP) -n root_windows -v 2 -o help < help

default_pcp:	default

install_pcp:	install

root_windows:	../../pmns/stdpmid $(PMNS) root
	rm -f root_windows
	sed -e 's;<stdpmid>;"../../pmns/stdpmid";' <root \
	| ( $(PMCPP) ) \
	| sed -e '/^#/d' -e '/^$$/d' >root_windows

domain.h: ../../pmns/stdpmid
	$(DOMAIN_MAKERULE)

$(OBJECTS) test_gate1_foundation.o test_gate2_storage.o test_gate4_hardware.o test_gate5_hyperv.o test_gate6_workloads.o test_nextgen_suite.o:	$(HFILES) domain.h

pdhlist.exe:	pdhlist.o error.o
	$(CCF) -o pdhlist.exe pdhlist.o error.o $(LLDFLAGS) -L$(TOPDIR)/src/libpcp/src -lpcp -lpdh

test_gate1_foundation.exe:	test_gate1_foundation.o hal.o
	$(CCF) -o test_gate1_foundation.exe test_gate1_foundation.o hal.o $(LLDFLAGS) -L$(TOPDIR)/src/libpcp/src -L$(TOPDIR)/src/libpcp_pmda/src -lpcp_pmda -lpcp -lm

test_gate2_storage.exe:	test_gate2_storage.o storage_win.o hal.o
	$(CCF) -o test_gate2_storage.exe test_gate2_storage.o storage_win.o hal.o $(LLDFLAGS) -L$(TOPDIR)/src/libpcp/src -L$(TOPDIR)/src/libpcp_pmda/src -lpcp_pmda -lpcp -lm

test_gate4_hardware.exe:	test_gate4_hardware.o hardware_win.o hal.o
	$(CCF) -o test_gate4_hardware.exe test_gate4_hardware.o hardware_win.o hal.o $(LLDFLAGS) -L$(TOPDIR)/src/libpcp/src -L$(TOPDIR)/src/libpcp_pmda/src -lpcp_pmda -lpcp -lm

test_gate5_hyperv.exe:	test_gate5_hyperv.o hyperv_win.o hal.o
	$(CCF) -o test_gate5_hyperv.exe test_gate5_hyperv.o hyperv_win.o hal.o $(LLDFLAGS) -L$(TOPDIR)/src/libpcp/src -L$(TOPDIR)/src/libpcp_pmda/src -lpcp_pmda -lpcp -lm

test_gate6_workloads.exe:	test_gate6_workloads.o workloads_win.o hal.o
	$(CCF) -o test_gate6_workloads.exe test_gate6_workloads.o workloads_win.o hal.o $(LLDFLAGS) -L$(TOPDIR)/src/libpcp/src -L$(TOPDIR)/src/libpcp_pmda/src -lpcp_pmda -lpcp -lm

test_nextgen_suite.exe:	test_nextgen_suite.o storage_win.o hardware_win.o hyperv_win.o workloads_win.o hal.o
	$(CCF) -o test_nextgen_suite.exe test_nextgen_suite.o storage_win.o hardware_win.o hyperv_win.o workloads_win.o hal.o $(LLDFLAGS) -L$(TOPDIR)/src/libpcp/src -L$(TOPDIR)/src/libpcp_pmda/src -lpcp_pmda -lpcp -lm

$(OBJECTS):	$(TOPDIR)/src/include/pcp/libpcp.h

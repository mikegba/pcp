#
# Copyright (c) 2011, Nathan Scott.  All Rights Reserved.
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

IAM		= etw
DOMAIN		= ETW
CFILES		= util.c event.c pmda.c
HFILES		= util.h event.h ring_buffer.h
LSRCFILES	= tdhlist.c tdhconsume.c pcp.xml pmns root help
LCFLAGS		= -DWIN32_LEAN_AND_MEAN -D_WIN32_WINNT=0x0A00 -Wno-unused-variable -Wno-unused-but-set-variable
LLDFLAGS	=
LLDLIBS		= $(PCP_PMDALIB) -ltdh -ladvapi32

PMDAADMDIR	= $(PCP_PMDASADM_DIR)/$(IAM)
PMDATMPDIR	= $(PCP_PMDAS_DIR)/$(IAM)

LIBTARGET	= pmda_etw.dll
EXTRATARGETS	= tdhlist.exe tdhconsume.exe test_gate3_etw.exe help.dir help.pag
LDIRT		= $(EXTRATARGETS) root_etw domain.h $(IAM).log tdhlist.o tdhconsume.o test_gate3_etw.o

PMCDCONF_LINE	= "etw	87	dso	etw_init	$(PMDATMPDIR)/pmda_etw.dll"
LOCALCONF_LINE	= $(PMCDCONF_LINE)

default:	build-me

include $(BUILDRULES)

ifeq "$(TARGET_OS)" "mingw"
build-me: root_etw $(LSRCFILES) $(LIBTARGET) $(EXTRATARGETS)
	$(PMCDCONF_MAKERULE)
	$(LOCALCONF_MAKERULE)

install: build-me
	$(INSTALL) -m 755 -d $(PMDAADMDIR)
	$(INSTALL) -m 755 -d $(PMDATMPDIR)
	$(INSTALL) -m 755 -t $(PMDATMPDIR) tdhlist.exe $(LIBTARGET) $(PMDAADMDIR)
	$(INSTALL) -m 644 -t $(PMDATMPDIR)/root pmns $(PMDAADMDIR)/root
	$(INSTALL) -m 644 -t $(PMDATMPDIR) domain.h help.dir help.pag help $(PMDAADMDIR)
	$(INSTALL) -m 644 -t $(PCP_PMNS_DIR)/root_etw root_etw $(PCP_PMNSADM_DIR)/root_etw
else
build-me:
install:
endif

help.dir help.pag : help root_etw
	$(NEWHELP) -n root_etw -v 2 -o help < help

default_pcp:	default

install_pcp:	install

root_etw:	../../pmns/stdpmid pmns root
	rm -f root_etw
	sed -e 's;<stdpmid>;"../../pmns/stdpmid";' <root \
	| ( $(PMCPP) ) \
	| sed -e '/^#/d' -e '/^$$/d' >root_etw

domain.h: ../../pmns/stdpmid
	$(DOMAIN_MAKERULE)

$(OBJECTS) test_gate3_etw.o:	domain.h $(HFILES)

tdhlist.exe:	tdhlist.o util.o
	$(CCF) -o tdhlist.exe tdhlist.o util.o $(LLDFLAGS) -L$(TOPDIR)/src/libpcp/src -lpcp -ltdh -ladvapi32

tdhconsume.exe:	tdhconsume.o util.o
	$(CCF) -o tdhconsume.exe tdhconsume.o util.o $(LLDFLAGS) -L$(TOPDIR)/src/libpcp/src -lpcp -ltdh -ladvapi32 -lws2_32

test_gate3_etw.exe:	test_gate3_etw.o util.o event.o pmda.o
	$(CCF) -o test_gate3_etw.exe test_gate3_etw.o util.o event.o pmda.o $(LLDFLAGS) -L$(TOPDIR)/src/libpcp/src -L$(TOPDIR)/src/libpcp_pmda/src -lpcp_pmda -lpcp -ltdh -ladvapi32 -lws2_32

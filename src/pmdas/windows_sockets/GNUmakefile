#
# Copyright (c) 2021-2026 Red Hat.  All Rights Reserved.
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

IAM		= sockets
DOMAIN		= SOCKETS
PMNSFILES	= root pmns
CMDTARGET	= pmda$(IAM)$(EXECSUFFIX)
LIBTARGET	= pmda_$(IAM).$(DSOSUFFIX)
PMDAINIT	= $(IAM)_init
EXTRATARGETS	= help.dir help.pag

PMDATMPDIR	= $(PCP_PMDAS_DIR)/$(IAM)
PMDAADMDIR	= $(PCP_PMDASADM_DIR)/$(IAM)
PMDACONFIG	= $(PCP_SYSCONF_DIR)/$(IAM)

CFILES		= pmda.c metrictab.c ss_refresh.c ss_parse.c
HFILES		= indom.h cluster.h ss_stats.h
LCFLAGS		= -DWIN32_LEAN_AND_MEAN -D_WIN32_WINNT=0x0A00 $(INVISIBILITY)
LLDFLAGS	=
LLDLIBS		= $(PCP_PMDALIB) -liphlpapi -lws2_32 -ladvapi32

SCRIPTS		= Install Remove
CONF		= filter.conf
DERIVED_CONF	= sockets-derived.conf
DERIVED_DIR	= $(PCP_VAR_DIR)/config/derived
VERSION_SCRIPT	= exports
LDIRT		= root_sockets domain.h $(VERSION_SCRIPT) $(IAM).log \
		  $(EXTRATARGETS) $(CMDTARGET) $(LIBTARGET)

PMCDCONF_LINE	= "$(IAM)	154	dso	$(IAM)_init	$(PMDATMPDIR)/$(LIBTARGET)"
LOCALCONF_LINE	= $(PMCDCONF_LINE)

default:	build-me

include $(BUILDRULES)

ifeq "$(TARGET_OS)" "mingw"
build-me: root_sockets $(LIBTARGET) $(CMDTARGET) $(EXTRATARGETS)
	$(PMCDCONF_MAKERULE)
	$(LOCALCONF_MAKERULE)

install: default
	$(INSTALL) -m 755 -d $(PMDAADMDIR)
	$(INSTALL) -m 755 -d $(PMDATMPDIR)
	$(INSTALL) -m 755 -d $(PMDACONFIG)
	$(INSTALL) -m 755 -d $(DERIVED_DIR)
	$(INSTALL) -m 644 -t $(PMDATMPDIR)/$(CONF) $(CONF) $(PMDACONFIG)/$(CONF)
	$(INSTALL) -m 644 -t $(PMDATMPDIR)/$(DERIVED_CONF) $(DERIVED_CONF) $(DERIVED_DIR)/sockets.conf
	$(INSTALL) -m 755 -t $(PMDATMPDIR) $(LIBTARGET) $(CMDTARGET) $(SCRIPTS) $(PMDAADMDIR)
	$(INSTALL) -m 644 -t $(PMDATMPDIR) domain.h help.dir help.pag help $(PMNSFILES) $(PMDAADMDIR)
	$(INSTALL) -m 644 -t $(PCP_PMNS_DIR)/root_sockets root_sockets $(PCP_PMNSADM_DIR)/root_sockets
else
build-me:
install:
endif

default_pcp : default

install_pcp : install

help.dir help.pag : help root_sockets
	$(NEWHELP) -n root_sockets -v 2 -o help < help

root_sockets: ../../pmns/stdpmid $(PMNSFILES)
	rm -f root_sockets
	sed -e 's;<stdpmid>;"../../pmns/stdpmid";' <root \
	| ( $(PMCPP) ) \
	| sed -e '/^#/d' -e '/^$$/d' >root_sockets

domain.h: ../../pmns/stdpmid
	$(DOMAIN_MAKERULE)

$(VERSION_SCRIPT):
	$(VERSION_SCRIPT_MAKERULE)

$(OBJECTS): domain.h ss_stats.h indom.h cluster.h $(TOPDIR)/src/include/pcp/libpcp.h
pmda.o: $(VERSION_SCRIPT)

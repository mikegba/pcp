#
# Copyright (c) 2026 Red Hat.  All Rights Reserved.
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

CFILES		= pmda.c metrictab.c darwin_pcb_parse.c darwin_pcb.c
HFILES		= indom.h cluster.h darwin_pcb.h
LCFLAGS		= $(INVISIBILITY)
LLDLIBS		= $(PCP_PMDALIB)

SCRIPTS		= Install Remove
CONF		= filter.conf
LSRCFILES	= help root pmns $(SCRIPTS) $(CONF)
VERSION_SCRIPT	= exports
LDIRT		= root_sockets domain.h $(VERSION_SCRIPT) $(IAM).log \
		  $(EXTRATARGETS) $(CMDTARGET) $(LIBTARGET) test_parse_pcblist_n

PMCDCONF_LINE	= "$(IAM)	154	dso	$(IAM)_init	$(PMDATMPDIR)/$(LIBTARGET)"
LOCALCONF_LINE	= $(PMCDCONF_LINE)

default:	build-me

include $(BUILDRULES)

ifeq "$(TARGET_OS)" "darwin"
build-me: root_sockets $(LIBTARGET) $(CMDTARGET) $(EXTRATARGETS)
	$(PMCDCONF_MAKERULE)
	$(LOCALCONF_MAKERULE)

install: default
	$(INSTALL) -m 755 -d $(PMDAADMDIR)
	$(INSTALL) -m 755 -d $(PMDATMPDIR)
	$(INSTALL) -m 755 -d $(PMDACONFIG)
	$(INSTALL) -m 755 -d $(PCP_PMNSADM_DIR)
	$(INSTALL) -m 755 -d $(PCP_PMNS_DIR)
	$(INSTALL) -m 644 -t $(PMDATMPDIR)/$(CONF) $(CONF) $(PMDACONFIG)/$(CONF)
	$(INSTALL) -m 755 -t $(PMDATMPDIR) $(LIBTARGET) $(CMDTARGET) $(SCRIPTS) $(PMDAADMDIR)
	$(INSTALL) -m 644 -t $(PMDATMPDIR) domain.h help.dir help.pag help $(PMNSFILES) $(PMDAADMDIR)
	$(INSTALL) -m 644 -t $(PCP_PMNS_DIR)/root_sockets root_sockets $(PCP_PMNSADM_DIR)/root_sockets
else
build-me:
install:
endif

default_pcp : default

install_pcp : install

test: darwin_pcb_parse.c test/test_parse_pcblist_n.c
	$(CC) -Wall -Wextra -I. -o test_parse_pcblist_n darwin_pcb_parse.c test/test_parse_pcblist_n.c -lm
	./test_parse_pcblist_n

.PHONY: test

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

$(OBJECTS): domain.h darwin_pcb.h indom.h cluster.h $(TOPDIR)/src/include/pcp/libpcp.h
pmda.o: $(VERSION_SCRIPT)

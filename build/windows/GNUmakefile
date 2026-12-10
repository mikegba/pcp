#
# Copyright (c) 2026 Performance Co-Pilot. All Rights Reserved.
#
# GNUmakefile for Windows MSI Packaging via msitools (wixl)
#

TOPDIR = ../..
include $(TOPDIR)/src/include/builddefs
-include ./GNUlocaldefs

MSITARGET = $(PACKAGE_NAME)-$(PACKAGE_VERSION)-$(PACKAGE_BUILD).msi
LDIRT = $(MSITARGET) pcp.wxs

default install install_pcp default_pcp :

pack_pcp : pcp.wxs.in
	@ HERE=`pwd`; export HERE; \
	DIST_DIR=$${DIST_ROOT:-$$HERE/../..}; \
	STAGE_DIR="$$HERE/stage"; \
	rm -rf "$$STAGE_DIR"; \
	mkdir -p "$$STAGE_DIR/bin" "$$STAGE_DIR/lib" "$$STAGE_DIR/etc" "$$STAGE_DIR/var/pmns" "$$STAGE_DIR/var/config/derived" "$$STAGE_DIR/var/config/pmie" "$$STAGE_DIR/var/config/pmchart" "$$STAGE_DIR/pmdas/pmcd" "$$STAGE_DIR/pmdas/windows" "$$STAGE_DIR/pmdas/etw" "$$STAGE_DIR/pmdas/sockets" "$$STAGE_DIR/manifests"; \
	cp "$$HERE/pcp.manifest" "$$STAGE_DIR/manifests/pcp.manifest"; \
	cp "$$HERE/pcp.conf" "$$STAGE_DIR/etc/pcp.conf"; \
	cp "$$HERE/pmcd.conf" "$$STAGE_DIR/etc/pmcd.conf"; \
	for f in pmcd.exe pminfo.exe pmdumplog.exe pmlogdump.exe pmlogger.exe pmcpp.exe pmproxy.exe pmlogreduce.exe pmlogextract.exe pmlogrewrite.exe pmlogsummary.exe pmlogcheck.exe pmlogmv.exe pmlogsize.exe pmlogpaste.exe pmloglabel.exe pmie.exe pmie_dump_stats.exe pmieconf.exe pmiestatus.exe pmval.exe pmstore.exe pmprobe.exe pmstat.exe pmdate.exe pmerr.exe pmdbg.exe pmlc.exe xz.exe pcp-eventlog.exe pcp-services.exe pcp-setevent.exe; do \
	    src=""; \
	    for d in "$$DIST_DIR/src/pmcd/src" "$$DIST_DIR/src/pminfo" "$$DIST_DIR/src/pmlogdump" "$$DIST_DIR/src/pmlogger/src" "$$DIST_DIR/src/pmcpp" "$$DIST_DIR/src/pmproxy/src" "$$DIST_DIR/src/pmproxy" "$$DIST_DIR/src/pmlogreduce" "$$DIST_DIR/src/pmlogextract" "$$DIST_DIR/src/pmlogrewrite" "$$DIST_DIR/src/pmlogsummary" "$$DIST_DIR/src/pmlogcheck" "$$DIST_DIR/src/pmlogmv" "$$DIST_DIR/src/pmlogsize" "$$DIST_DIR/src/pmlogpaste" "$$DIST_DIR/src/pmloglabel" "$$DIST_DIR/src/pmie/src" "$$DIST_DIR/src/pmieconf" "$$DIST_DIR/src/pmiestatus" "$$DIST_DIR/src/pmval" "$$DIST_DIR/src/pmstore" "$$DIST_DIR/src/pmprobe" "$$DIST_DIR/src/pmstat" "$$DIST_DIR/src/pmdate" "$$DIST_DIR/src/pmerr" "$$DIST_DIR/src/pmdbg" "$$DIST_DIR/src/pmlc" "$$DIST_DIR/src/win32ctl/services" "$$DIST_DIR/smoketest/bin" /mingw64/bin; do \
	        if test -f "$$d/$$f"; then src="$$d/$$f"; break; fi; \
	    done; \
	    if test -z "$$src"; then \
	        src=`find "$$DIST_DIR/src" "$$DIST_DIR" -name "$$f" 2>/dev/null | head -n 1`; \
	    fi; \
	    if test -n "$$src" && test -f "$$src"; then \
	        cp "$$src" "$$STAGE_DIR/bin/"; \
	    fi; \
	done; \
	if test ! -f "$$STAGE_DIR/bin/pmdumplog.exe" && test -f "$$STAGE_DIR/bin/pmlogdump.exe"; then \
	    cp "$$STAGE_DIR/bin/pmlogdump.exe" "$$STAGE_DIR/bin/pmdumplog.exe"; \
	fi; \
	for f in libpcp.dll libpcp_pmda.dll libpcp_pmcd.dll libpcp_archive.dll libpcp_web.dll libpcp_mmv.dll libpcp_import.dll libpcp_gui.dll; do \
	    src=""; \
	    for d in "$$DIST_DIR/src/libpcp/src" "$$DIST_DIR/src/libpcp_pmda/src" "$$DIST_DIR/src/libpcp_pmcd/src" "$$DIST_DIR/src/libpcp_archive/src" "$$DIST_DIR/src/libpcp_web/src" "$$DIST_DIR/src/libpcp_mmv/src" "$$DIST_DIR/src/libpcp_import/src" "$$DIST_DIR/src/libpcp_gui/src" "$$DIST_DIR/smoketest/lib" "$$DIST_DIR/smoketest/bin"; do \
	        if test -f "$$d/$$f"; then src="$$d/$$f"; break; fi; \
	    done; \
	    if test -z "$$src"; then \
	        src=`find "$$DIST_DIR/src" "$$DIST_DIR" -name "$$f" 2>/dev/null | head -n 1`; \
	    fi; \
	    if test -n "$$src" && test -f "$$src"; then \
	        cp "$$src" "$$STAGE_DIR/lib/"; \
	        cp "$$src" "$$STAGE_DIR/bin/"; \
	    fi; \
	done; \
	for f in libgcc_s_seh-1.dll libwinpthread-1.dll liblzma-5.dll libsystre-0.dll libtre-5.dll libintl-8.dll libiconv-2.dll libuv-1.dll libssl-4-x64.dll libcrypto-4-x64.dll libssl-3-x64.dll libcrypto-3-x64.dll libsqlite3-0.dll libz-1.dll zlib1.dll; do \
	    src=""; \
	    for d in /mingw64/bin /usr/x86_64-w64-mingw32/sys-root/mingw/bin "$$DIST_DIR/smoketest/bin" "$$DIST_DIR/smoketest/lib"; do \
	        if test -f "$$d/$$f"; then src="$$d/$$f"; break; fi; \
	    done; \
	    if test -n "$$src" && test -f "$$src"; then \
	        cp "$$src" "$$STAGE_DIR/lib/"; \
	        cp "$$src" "$$STAGE_DIR/bin/"; \
	    fi; \
	done; \
	if command -v objdump >/dev/null 2>&1; then \
	    for pass in 1 2; do \
	        for dll in `objdump -p "$$STAGE_DIR"/bin/*.exe "$$STAGE_DIR"/lib/*.dll "$$STAGE_DIR"/pmdas/*/*.dll "$$STAGE_DIR"/pmdas/*/*.exe 2>/dev/null | sed -n 's/^[ 	]*DLL Name:[ 	]*//p' | sort -u`; do \
	            if test ! -f "$$STAGE_DIR/lib/$$dll"; then \
	                for d in /mingw64/bin /usr/x86_64-w64-mingw32/sys-root/mingw/bin; do \
	                    if test -f "$$d/$$dll"; then \
	                        cp "$$d/$$dll" "$$STAGE_DIR/lib/"; \
	                        cp "$$d/$$dll" "$$STAGE_DIR/bin/"; \
	                        break; \
	                    fi; \
	                done; \
	            fi; \
	        done; \
	    done; \
	fi; \
	for f in pmda_pmcd.dll root_pmcd; do \
	    src=""; \
	    for d in "$$DIST_DIR/src/pmdas/pmcd/src" "$$DIST_DIR/src/pmdas/pmcd"; do \
	        if test -f "$$d/$$f"; then src="$$d/$$f"; break; fi; \
	    done; \
	    if test -z "$$src"; then \
	        src=`find "$$DIST_DIR" -path "*/pmcd/$$f" -o -path "*/pmcd/src/$$f" 2>/dev/null | head -n 1`; \
	    fi; \
	    if test -n "$$src" && test -f "$$src"; then \
	        cp "$$src" "$$STAGE_DIR/pmdas/pmcd/"; \
	    fi; \
	done; \
	for f in pmda_windows.dll pdhlist.exe root_windows domain.h help.dir help.pag windows-derived.conf windows.pmie; do \
	    src=""; \
	    if test -f "$$DIST_DIR/src/pmdas/windows/$$f"; then \
	        src="$$DIST_DIR/src/pmdas/windows/$$f"; \
	    else \
	        src=`find "$$DIST_DIR" -path "*/windows/$$f" 2>/dev/null | head -n 1`; \
	    fi; \
	    if test -n "$$src" && test -f "$$src"; then \
	        cp "$$src" "$$STAGE_DIR/pmdas/windows/"; \
	    fi; \
	done; \
	if test -f "$$STAGE_DIR/pmdas/windows/windows-derived.conf"; then \
	    cp "$$STAGE_DIR/pmdas/windows/windows-derived.conf" "$$STAGE_DIR/var/config/derived/windows.conf"; \
	fi; \
	if test -f "$$STAGE_DIR/pmdas/windows/windows.pmie"; then \
	    cp "$$STAGE_DIR/pmdas/windows/windows.pmie" "$$STAGE_DIR/var/config/pmie/config.windows"; \
	fi; \
	for f in pmda_etw.dll tdhlist.exe root_etw domain.h help.dir help.pag; do \
	    src=""; \
	    if test -f "$$DIST_DIR/src/pmdas/etw/$$f"; then \
	        src="$$DIST_DIR/src/pmdas/etw/$$f"; \
	    else \
	        src=`find "$$DIST_DIR" -path "*/etw/$$f" 2>/dev/null | head -n 1`; \
	    fi; \
	    if test -n "$$src" && test -f "$$src"; then \
	        cp "$$src" "$$STAGE_DIR/pmdas/etw/"; \
	    fi; \
	done; \
	for f in WindowsSystemOverview WindowsMemoryAndPools WindowsStorageAndMiniFilters WindowsETWLatencyAndNetwork WindowsHardwareAndThermals WindowsHyperVVirtualization; do \
	    if test -f "$$DIST_DIR/src/pmchart/views/$$f"; then \
	        cp "$$DIST_DIR/src/pmchart/views/$$f" "$$STAGE_DIR/var/config/pmchart/"; \
	    fi; \
	done; \
	for f in pmda_sockets.dll pmdasockets.exe root_sockets domain.h help.dir help.pag filter.conf sockets-derived.conf; do \
	    src=""; \
	    if test -f "$$DIST_DIR/src/pmdas/windows_sockets/$$f"; then \
	        src="$$DIST_DIR/src/pmdas/windows_sockets/$$f"; \
	    else \
	        src=`find "$$DIST_DIR" -path "*/windows_sockets/$$f" -o -path "*/sockets/$$f" 2>/dev/null | head -n 1`; \
	    fi; \
	    if test -n "$$src" && test -f "$$src"; then \
	        cp "$$src" "$$STAGE_DIR/pmdas/sockets/"; \
	    fi; \
	done; \
	if test -f "$$STAGE_DIR/pmdas/sockets/sockets-derived.conf"; then \
	    cp "$$STAGE_DIR/pmdas/sockets/sockets-derived.conf" "$$STAGE_DIR/var/config/derived/sockets.conf"; \
	fi; \
	if test -f "$$HERE/../../src/pmns/stdpmid"; then \
	    cp "$$HERE/../../src/pmns/stdpmid" "$$STAGE_DIR/var/pmns/stdpmid"; \
	fi; \
	if test -f "$$STAGE_DIR/pmdas/windows/root_windows"; then \
	    cp "$$STAGE_DIR/pmdas/windows/root_windows" "$$STAGE_DIR/var/pmns/root_windows"; \
	    cp "$$STAGE_DIR/pmdas/windows/root_windows" "$$STAGE_DIR/var/pmns/root"; \
	fi; \
	if test -f "$$STAGE_DIR/pmdas/sockets/root_sockets"; then \
	    cp "$$STAGE_DIR/pmdas/sockets/root_sockets" "$$STAGE_DIR/var/pmns/root_sockets"; \
	    if test -f "$$STAGE_DIR/var/pmns/root_windows"; then \
	        sed -e '/^root {/,/^}/ s/^\([ 	]*process\)\r*$$/\1\n    pmcd\n    etw/' -e '/^network {/,/^}/ s/^\([ 	]*tcp\)\r*$$/\1\n    persocket/' "$$STAGE_DIR/var/pmns/root_windows" > "$$STAGE_DIR/var/pmns/root"; \
	        sed -n '/^network\.persocket {/,$$p' "$$STAGE_DIR/pmdas/sockets/root_sockets" >> "$$STAGE_DIR/var/pmns/root"; \
	        if test -f "$$STAGE_DIR/pmdas/etw/root_etw"; then \
	            cp "$$STAGE_DIR/pmdas/etw/root_etw" "$$STAGE_DIR/var/pmns/root_etw"; \
	            sed -n '/^etw {/,$$p' "$$STAGE_DIR/pmdas/etw/root_etw" >> "$$STAGE_DIR/var/pmns/root"; \
	        fi; \
	        if test -f "$$STAGE_DIR/pmdas/pmcd/root_pmcd"; then \
	            cp "$$STAGE_DIR/pmdas/pmcd/root_pmcd" "$$STAGE_DIR/var/pmns/root_pmcd"; \
	            sed -n '/^pmcd {/,$$p' "$$STAGE_DIR/pmdas/pmcd/root_pmcd" | sed -e 's/PMCD:/2:/g' -e '/^\/\*/,/\*\//d' -e '/^#/d' >> "$$STAGE_DIR/var/pmns/root"; \
	        fi; \
	    fi; \
	fi; \
	rt_lines=""; \
	for f in `cd "$$STAGE_DIR/lib" && ls *.dll 2>/dev/null | sort`; do \
	    case "$$f" in \
	        libpcp*.dll) ;; \
	        *) \
	            fid=`echo "$$f" | sed 's/[^A-Za-z0-9_.]/_/g'`; \
	            rt_lines="$$rt_lines              <File Id=\"$$fid\" Source=\"\$$(var.SourceDir)/lib/$$f\" />\n" ;; \
	    esac; \
	done; \
	sed -e 's|@PACKAGE_NAME@|$(PACKAGE_NAME)|g' \
	    -e 's|@PACKAGE_VERSION@|$(PACKAGE_VERSION)|g' \
	    -e 's|@PACKAGE_BUILD@|$(PACKAGE_BUILD)|g' \
	    -e "s|@RUNTIME_DLL_FILES@|$${rt_lines%\\n}|" \
	    pcp.wxs.in > pcp.wxs; \
	WIXL_BIN=$${WIXL:-`command -v wixl 2>/dev/null`}; \
	if test -z "$$WIXL_BIN"; then \
	    for w in /ucrt64/bin/wixl /clang64/bin/wixl /mingw64/bin/wixl; do \
	        if test -x "$$w"; then WIXL_BIN="$$w"; break; fi; \
	    done; \
	fi; \
	if test -n "$$WIXL_BIN" && test -x "$$WIXL_BIN"; then \
	    echo "== Generating Windows MSI package using $$WIXL_BIN =="; \
	    "$$WIXL_BIN" -v -a x64 \
		-D Version="$(PACKAGE_VERSION)" \
		-D SourceDir="$$STAGE_DIR" \
		-o "$$HERE/$(MSITARGET)" \
		pcp.wxs || exit 1; \
	    echo "Wrote: $$HERE/$(MSITARGET)"; \
	else \
	    echo "Notice: wixl not found or not executable, skipping MSI creation."; \
	fi; \
	rm -rf "$$STAGE_DIR"

pcp.wxs : pcp.wxs.in
	sed -e 's|@PACKAGE_NAME@|$(PACKAGE_NAME)|g' \
	    -e 's|@PACKAGE_VERSION@|$(PACKAGE_VERSION)|g' \
	    -e 's|@PACKAGE_BUILD@|$(PACKAGE_BUILD)|g' \
	    -e 's|@RUNTIME_DLL_FILES@||' \
	    $? > $@

include $(BUILDRULES)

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
	mkdir -p "$$STAGE_DIR/bin" "$$STAGE_DIR/bin/platforms" "$$STAGE_DIR/lib" "$$STAGE_DIR/lib/python/pcp" "$$STAGE_DIR/etc" "$$STAGE_DIR/etc/labels" "$$STAGE_DIR/etc/dstat" "$$STAGE_DIR/var/pmns" "$$STAGE_DIR/var/config/derived" "$$STAGE_DIR/var/config/pmie" "$$STAGE_DIR/var/config/pmchart" "$$STAGE_DIR/pmdas/pmcd" "$$STAGE_DIR/pmdas/windows" "$$STAGE_DIR/pmdas/etw" "$$STAGE_DIR/pmdas/sockets" "$$STAGE_DIR/manifests"; \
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
	for f in pcp-htop.exe pcp-atop.exe pcp-atopsar.exe pmpython.exe mmvdump.exe pmdumptext.exe pmchart.exe pmtime.exe pmquery.exe; do \
	    src=""; \
	    for d in "$$DIST_DIR/src/pcp/htop" "$$DIST_DIR/src/pcp/atop" "$$DIST_DIR/src/pmpython" "$$DIST_DIR/src/pmdas/mmv/src" "$$DIST_DIR/src/pmdumptext/build/release" "$$DIST_DIR/src/pmchart/build/release" "$$DIST_DIR/src/pmtime/build/release" "$$DIST_DIR/src/pmquery/build/release"; do \
	        if test -f "$$d/$$f"; then src="$$d/$$f"; break; fi; \
	    done; \
	    if test -n "$$src" && test -f "$$src"; then \
	        cp "$$src" "$$STAGE_DIR/bin/"; \
	    fi; \
	done; \
	if test -f "$$DIST_DIR/src/pmlogconf/pmlogconf.sh"; then cp "$$DIST_DIR/src/pmlogconf/pmlogconf.sh" "$$STAGE_DIR/bin/pmlogconf"; fi; \
	if test -f "$$DIST_DIR/src/pcp/pcp.sh"; then cp "$$DIST_DIR/src/pcp/pcp.sh" "$$STAGE_DIR/bin/pcp"; fi; \
	for pyf in "$$DIST_DIR"/src/pmrep/pmrep.py "$$DIST_DIR"/src/pcp2*/pcp2*.py "$$DIST_DIR"/src/pcp/*/pcp-*.py; do \
	    if test -f "$$pyf"; then cp "$$pyf" "$$STAGE_DIR/bin/"; fi; \
	done; \
	for qplat in /mingw64/share/qt5/plugins/platforms/qwindows.dll /usr/x86_64-w64-mingw32/sys-root/mingw/lib/qt5/plugins/platforms/qwindows.dll; do \
	    if test -f "$$qplat"; then cp "$$qplat" "$$STAGE_DIR/bin/platforms/qwindows.dll"; break; fi; \
	done; \
	for pyd in `find "$$DIST_DIR/src/python/build" -name "*.pyd" 2>/dev/null`; do \
	    cp "$$pyd" "$$STAGE_DIR/lib/python/"; \
	done; \
	if test -f "$$DIST_DIR/src/python/sitecustomize.py"; then cp "$$DIST_DIR/src/python/sitecustomize.py" "$$STAGE_DIR/lib/python/"; fi; \
	for pym in "$$DIST_DIR"/src/python/pcp/*.py; do \
	    if test -f "$$pym"; then cp "$$pym" "$$STAGE_DIR/lib/python/pcp/"; fi; \
	done; \
	for df in "$$DIST_DIR"/src/pcp/dstat/plugins/*; do \
	    bn=`basename "$$df"`; \
	    if test -f "$$df" && test "$$bn" != "GNUmakefile"; then cp "$$df" "$$STAGE_DIR/etc/dstat/"; fi; \
	done; \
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
	for pd in summary logger pipe trace shping weblog cisco txmon apache mailq sendmail sample simple trivial mmv pmimport nvidia valkey openmetrics opentelemetry elasticsearch mongodb mssql netcheck rabbitmq haproxy uwsgi unbound chrony postgresql; do \
	    if test -d "$$DIST_DIR/src/pmdas/$$pd"; then \
	        mkdir -p "$$STAGE_DIR/pmdas/$$pd"; \
	        for pf in "$$DIST_DIR"/src/pmdas/$$pd/*.exe "$$DIST_DIR"/src/pmdas/$$pd/*.dll "$$DIST_DIR"/src/pmdas/$$pd/src/*.exe "$$DIST_DIR"/src/pmdas/$$pd/src/*.dll "$$DIST_DIR"/src/pmdas/$$pd/pmda*.python "$$DIST_DIR"/src/pmdas/$$pd/Install "$$DIST_DIR"/src/pmdas/$$pd/Remove "$$DIST_DIR"/src/pmdas/$$pd/pmns* "$$DIST_DIR"/src/pmdas/$$pd/root* "$$DIST_DIR"/src/pmdas/$$pd/domain.h* "$$DIST_DIR"/src/pmdas/$$pd/help* "$$DIST_DIR"/src/pmdas/$$pd/*.conf "$$DIST_DIR"/src/pmdas/$$pd/README; do \
	            if test -f "$$pf"; then cp "$$pf" "$$STAGE_DIR/pmdas/$$pd/"; fi; \
	        done; \
	    fi; \
	done; \
	if command -v objdump >/dev/null 2>&1; then \
	    for pass in 1 2 3 4; do \
	        for dll in `objdump -p "$$STAGE_DIR"/bin/*.exe "$$STAGE_DIR"/bin/platforms/*.dll "$$STAGE_DIR"/lib/lib[A-Za-z]*.dll "$$STAGE_DIR"/lib/Qt*.dll "$$STAGE_DIR"/lib/zlib*.dll "$$STAGE_DIR"/pmdas/*/*.dll "$$STAGE_DIR"/pmdas/*/*.exe 2>/dev/null | sed -n 's/^[ 	]*DLL Name:[ 	]*//p' | sort -u`; do \
	            case "$$dll" in libpython*.dll|python*.dll) continue ;; esac; \
	            if test ! -f "$$STAGE_DIR/lib/$$dll"; then \
	                for d in /mingw64/bin /usr/x86_64-w64-mingw32/sys-root/mingw/bin; do \
	                    if test -f "$$d/$$dll"; then \
	                        cp "$$d/$$dll" "$$STAGE_DIR/lib/"; \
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
	            fid=`echo "lib_$$f" | sed 's/[^A-Za-z0-9_.]/_/g'`; \
	            rt_lines="$$rt_lines              <File Id=\"$$fid\" Source=\"\$$(var.SourceDir)/lib/$$f\" />\n" ;; \
	    esac; \
	done; \
	eb_lines=""; \
	for f in pcp-htop.exe pcp-atop.exe pcp-atopsar.exe pmpython.exe mmvdump.exe pmdumptext.exe pmchart.exe pmtime.exe pmquery.exe pmlogconf pcp `cd "$$STAGE_DIR/bin" && ls *.py 2>/dev/null | sort`; do \
	    if test -f "$$STAGE_DIR/bin/$$f"; then \
	        fid=`echo "bin_$$f" | sed 's/[^A-Za-z0-9_.]/_/g'`; \
	        eb_lines="$$eb_lines              <File Id=\"$$fid\" Source=\"\$$(var.SourceDir)/bin/$$f\" />\n"; \
	    fi; \
	done; \
	qp_lines=""; \
	for f in `cd "$$STAGE_DIR/bin/platforms" && ls *.dll 2>/dev/null | sort`; do \
	    fid=`echo "qtplat_$$f" | sed 's/[^A-Za-z0-9_.]/_/g'`; \
	    qp_lines="$$qp_lines                <File Id=\"$$fid\" Source=\"\$$(var.SourceDir)/bin/platforms/$$f\" />\n"; \
	done; \
	pys_lines=""; \
	for f in `cd "$$STAGE_DIR/lib/python" && ls *.pyd *.py 2>/dev/null | sort`; do \
	    fid=`echo "pysite_$$f" | sed 's/[^A-Za-z0-9_.]/_/g'`; \
	    pys_lines="$$pys_lines                <File Id=\"$$fid\" Source=\"\$$(var.SourceDir)/lib/python/$$f\" />\n"; \
	done; \
	pyp_lines=""; \
	for f in `cd "$$STAGE_DIR/lib/python/pcp" && ls *.py 2>/dev/null | sort`; do \
	    fid=`echo "pypcp_$$f" | sed 's/[^A-Za-z0-9_.]/_/g'`; \
	    pyp_lines="$$pyp_lines                  <File Id=\"$$fid\" Source=\"\$$(var.SourceDir)/lib/python/pcp/$$f\" />\n"; \
	done; \
	ds_lines=""; \
	for f in `cd "$$STAGE_DIR/etc/dstat" && ls * 2>/dev/null | sort`; do \
	    fid=`echo "dstat_$$f" | sed 's/[^A-Za-z0-9_.]/_/g'`; \
	    ds_lines="$$ds_lines                <File Id=\"$$fid\" Source=\"\$$(var.SourceDir)/etc/dstat/$$f\" />\n"; \
	done; \
	ep_dirs=""; \
	ep_refs=""; \
	pidx=100; \
	for pd in summary logger pipe trace shping weblog cisco txmon apache mailq sendmail sample simple trivial mmv pmimport nvidia valkey openmetrics opentelemetry elasticsearch mongodb mssql netcheck rabbitmq haproxy uwsgi unbound chrony postgresql; do \
	    if test -d "$$STAGE_DIR/pmdas/$$pd"; then \
	        pfiles=`cd "$$STAGE_DIR/pmdas/$$pd" && ls * 2>/dev/null | sort`; \
	        if test -n "$$pfiles"; then \
	            pidx=`expr $$pidx + 1`; \
	            did=`echo "PMDA_DIR_$$pd" | sed 's/[^A-Za-z0-9_]/_/g'`; \
	            cid=`echo "PmdaComp_$$pd" | sed 's/[^A-Za-z0-9_]/_/g'`; \
	            guid=`printf "7F4E2A00-9B1C-4D3E-8A5F-000000000%03d" $$pidx`; \
	            ep_dirs="$$ep_dirs            <Directory Id=\"$$did\" Name=\"$$pd\">\n              <Component Id=\"$$cid\" Guid=\"$$guid\" Win64=\"yes\">\n                <CreateFolder />\n"; \
	            for pf in $$pfiles; do \
	                if test -f "$$STAGE_DIR/pmdas/$$pd/$$pf"; then \
	                    fid=`echo "pmda_$${pd}_$$pf" | sed 's/[^A-Za-z0-9_.]/_/g'`; \
	                    ep_dirs="$$ep_dirs                <File Id=\"$$fid\" Source=\"\$$(var.SourceDir)/pmdas/$$pd/$$pf\" />\n"; \
	                fi; \
	            done; \
	            ep_dirs="$$ep_dirs              </Component>\n            </Directory>\n"; \
	            ep_refs="$$ep_refs      <ComponentRef Id=\"$$cid\" />\n"; \
	        fi; \
	    fi; \
	done; \
	sed -e 's|@PACKAGE_NAME@|$(PACKAGE_NAME)|g' \
	    -e 's|@PACKAGE_VERSION@|$(PACKAGE_VERSION)|g' \
	    -e 's|@PACKAGE_BUILD@|$(PACKAGE_BUILD)|g' \
	    -e "s|@RUNTIME_DLL_FILES@|$${rt_lines%\\n}|" \
	    -e "s|@EXTRA_BIN_FILES@|$${eb_lines%\\n}|" \
	    -e "s|@QT_PLATFORM_FILES@|$${qp_lines%\\n}|" \
	    -e "s|@PYTHON_SITE_FILES@|$${pys_lines%\\n}|" \
	    -e "s|@PYTHON_PKG_FILES@|$${pyp_lines%\\n}|" \
	    -e "s|@DSTAT_CONFIG_FILES@|$${ds_lines%\\n}|" \
	    -e "s|@EXTRA_PMDA_DIRS@|$${ep_dirs%\\n}|" \
	    -e "s|@EXTRA_PMDA_REFS@|$${ep_refs%\\n}|" \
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
	    -e 's|@EXTRA_BIN_FILES@||' \
	    -e 's|@QT_PLATFORM_FILES@||' \
	    -e 's|@PYTHON_SITE_FILES@||' \
	    -e 's|@PYTHON_PKG_FILES@||' \
	    -e 's|@DSTAT_CONFIG_FILES@||' \
	    -e 's|@EXTRA_PMDA_DIRS@||' \
	    -e 's|@EXTRA_PMDA_REFS@||' \
	    $? > $@

include $(BUILDRULES)

AM_CPPFLAGS = -I$(top_srcdir)/inc -DACCOUNTING_DBDIR='"$(DBDIR)"' -DACCOUNTING_SQLDIR='"$(sqldir)"'
AM_CXXFLAGS = -Wall -Wextra -O3 -march=$(MARCH) -mtune=$(MTUNE) -pipe -std=c++23

DB_GROUP = accounting

bin_PROGRAMS = build/bin/accounting

-include $(srcdir)/sources.mk
EXTRA_DIST = sources.mk $(cpp_files)

objects = $(cpp_files:src/%.cpp=build/obj/%.o)

sqldir = $(pkgdatadir)/sql

dist_man_MANS = manpages/accounting.1

dist_sql_DATA = $(wildcard sql/*.sql)

build_bin_accounting_SOURCES = 
nodist_EXTRA_build_bin_accounting_SOURCES = dummy.cpp
build_bin_accounting_LDADD = $(objects)
build_bin_accounting_DEPENDENCIES = $(objects)

$(objects): build/obj/%.o: src/%.cpp
	$(MKDIR_P) $(@D)
	$(CXXCOMPILE) -MMD -MP -c $< -o $@

-include $(objects:.o=.d)

install-data-local:
	install -d -m 3770 -g "$(DB_GROUP)" -o root "$(DESTDIR)$(DBDIR)"
	$(MKDIR_P) "$(DESTDIR)$(includedir)"	
	rsync -r --exclude='*.hxx' "$(srcdir)/inc/" "$(DESTDIR)$(includedir)/"

install-exec-hook:	
	install -m 2755 -o root -g"$(DB_GROUP)"  "$(bin_PROGRAMS)" "$(DESTDIR)$(bindir)/$(notdir $(bin_PROGRAMS))"

uninstall-hook:
	cd "$(srcdir)/inc" && find . -type f ! -name '*.hxx' -exec rm -f "$(DESTDIR)$(includedir)/{}" \;
	cd "$(srcdir)/inc" && find . -mindepth 1 -depth -type d -exec rmdir --ignore-fail-on-non-empty "$(DESTDIR)$(includedir)/{}" \;
	-rmdir "$(DESTDIR)$(sqldir)" "$(DESTDIR)$(pkgdatadir)"
	@if [ -n "$$(ls -A "$(DESTDIR)$(DBDIR)" 2>/dev/null)" ]; then \
	  echo "Leaving the files in $(DESTDIR)$(DBDIR)"; \
	elif [ -d "$(DESTDIR)$(DBDIR)" ]; then \
	  rmdir "$(DESTDIR)$(DBDIR)"; \
	fi

CLEANFILES = $(objects) $(objects:.o=.d)

.PHONY: reinstall
reinstall:
	$(MAKE) $(AM_MAKEFLAGS) all
	$(MAKE) $(AM_MAKEFLAGS) uninstall
	$(MAKE) $(AM_MAKEFLAGS) install

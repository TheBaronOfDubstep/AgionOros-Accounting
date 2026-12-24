AM_CPPFLAGS = -I$(top_srcdir)/inc -DACCOUNTING_DBDIR='"$(DBDIR)"' -DACCOUNTING_SQLDIR='"$(sqldir)"'
AM_CXXFLAGS = -Wall -Wextra -O3 -march=alderlake -mtune=alderlake -pipe

DB_GROUP = accounting

bin_PROGRAMS = build/bin/accounting

cpp_files = src/main.cpp src/Transaction.cpp src/DatabaseHelper.cpp
objects = $(cpp_files:src/%.cpp=build/obj/%.o)

sqldir = $(pkgdatadir)/sql

dist_sql_DATA = $(wildcard sql/*.sql)

build_bin_accounting_SOURCES = 
EXTRA_build_bin_accounting_SOURCES = $(cpp_files)
build_bin_accounting_LDADD = $(objects)
build_bin_accounting_DEPENDENCIES = $(objects)

$(objects): build/obj/%.o: src/%.cpp
	$(MKDIR_P) $(@D)
	$(CXXCOMPILE) -MMD -MP -c $< -o $@

-include $(objects:.o=.d)

install-data-local:
	install -d -m 2755 -g "$(DB_GROUP)" -o root "$(DESTDIR)$(DBDIR)"
	$(MKDIR_P) "$(DESTDIR)$(includedir)"	
	rsync -r --exclude='*.hxx' "$(srcdir)/inc/" "$(DESTDIR)$(includedir)/"

CLEANFILES = $(objects) $(objects:.o=.d)

uninstall-local:
	cd $(srcdir)/inc

AM_CPPFLAGS = -I$(top_srcdir)/inc -DACCOUNTING_DBDIR='"$(DBDIR)"'
AM_CXXFLAGS = -Wall -Wextra -O3 -march=alderlake -mtune=alderlake -pipe

DB_GROUP = accounting

bin_PROGRAMS = build/bin/accounting

cpp_files = src/main.cpp src/Transaction.cpp
objects = $(cpp_files:src/%.cpp=build/obj/%.o)

build_bin_accounting_SOURCES = 
EXTRA_build_bin_accounting_SOURCES = $(cpp_files) inc/Transaction.h
build_bin_accounting_LDADD = $(objects)
build_bin_accounting_DEPENDENCIES = $(objects)

$(objects): build/obj/%.o: src/%.cpp
	$(MKDIR_P) $(@D)
	$(CXXCOMPILE) -MMD -MP -c $< -o $@

-include $(objects:.o=.d)

install-data-local:
	install -d -m 3770 -g "$(DB_GROUP)" "$(DESTDIR)$(DBDIR)"
	$(MKDIR_P) "$(DESTDIR)$(includedir)"
	cp -r "$(srcdir)/inc/.*" "$(DESTDIR)$(includedir)/"

CLEANFILES = $(objects) $(objects:.o=.d)

<F9><F9><F9><F9><F9><F9><F9><F7><F9><F9><F9><F9>uninstall-local:
	cd'$(srcdir!!!!!)/inc

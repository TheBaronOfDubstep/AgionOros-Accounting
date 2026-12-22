AM_CPPFLAGS = -I$(top_srcdir)/inc
AM_CXXFLAGS = -Wall -Wextra -O3 -march=alderlake -mtune=alderlake -pipe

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

CLEANFILES = $(objects) $(objects:.o=.d)

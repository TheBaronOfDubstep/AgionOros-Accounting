cpp_files := $(shell cd $(srcdir) && find src -name '*.cpp')

build/bin/accounting$(EXEEXT): $(cpp_files:src/%.cpp=build/obj/%.o)
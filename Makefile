CXX = g++

WARNINGS = -Wall -Wextra -Wshadow -pedantic -Wno-keyword-macro
CXXFLAGS = $(WARNINGS) -std=c++23 -O2
DEBUGFLAGS = $(WARNINGS) -std=c++23 -g -O1 \
	-fsanitize=address,undefined -fno-omit-frame-pointer \
	-D_LIBCPP_HARDENING_MODE=_LIBCPP_HARDENING_MODE_DEBUG

# Usage:
#   make 1138f       -> optimized build of 1138f.cpp into ./1138f
#   make 1138f-dbg   -> sanitizer/bounds-checked build into ./1138f-dbg

%: %.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

%-dbg: %.cpp
	$(CXX) $(DEBUGFLAGS) $< -o $@

.PHONY: clean cleanall

clean:
	rm -f *-dbg
	rm -rf *-dbg.dSYM

# Deletes only compiled binaries: for each foo.cpp, removes foo and foo-dbg
# (plus any .dSYM debug-symbol folders). Nothing else is touched.
BINARIES = $(patsubst %.cpp,%,$(wildcard *.cpp))

cleanall: clean
	rm -f $(BINARIES)
	rm -rf $(addsuffix .dSYM,$(BINARIES))

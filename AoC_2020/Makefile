CXXFLAGS ?= -O2
DAYS := 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20 21 22 23 24 25
PROGRAMS := $(addprefix .build/day,$(DAYS))

.PHONY: run build clean
run: build
	@status=0; for program in $(PROGRAMS); do \
		printf '\n== %s ==\n' "$${program##*/}"; \
		"$$program" || status=1; \
	done; exit $$status

build: $(PROGRAMS)

.build/day%: day%.cpp | .build
	$(CXX) $(CPPFLAGS) -std=c++17 $(CXXFLAGS) $< $(LDFLAGS) $(LDLIBS) -o $@

.build:
	mkdir -p $@

clean:
	$(RM) -r .build

CXXFLAGS ?= -O2

BUILD_DIR := .build
DAYS := 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17p1 17p2 18 19 20 21 22 23 24 25
PROGRAMS := $(addprefix day,$(DAYS))
BINARIES := $(addprefix $(BUILD_DIR)/,$(PROGRAMS))

.PHONY: all build run clean

all: run

build: $(BINARIES)

run: build
	@status=0; \
	for program in $(PROGRAMS); do \
		case "$$program" in \
			day20) printf '%s\n' 'Skipping day20 (empty stub)'; continue ;; \
			day17p1|day17p2) input=inputs/day17.txt ;; \
			*) input="inputs/$$program.txt" ;; \
		esac; \
		if [ ! -s "$$input" ]; then \
			printf 'Skipping %s (missing or empty: %s)\n' "$$program" "$$input"; \
			continue; \
		fi; \
		printf '\n== %s ==\n' "$$program"; \
		if ! "$(BUILD_DIR)/$$program"; then \
			printf '%s failed\n' "$$program" >&2; \
			status=1; \
		fi; \
	done; \
	exit "$$status"

$(BUILD_DIR)/%: %.cpp | $(BUILD_DIR)
	$(CXX) $(CPPFLAGS) -std=c++17 $(CXXFLAGS) $< $(LDFLAGS) $(LDLIBS) -o $@

$(BUILD_DIR):
	mkdir -p $@

clean:
	rm -rf $(BUILD_DIR)

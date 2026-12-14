CARGO ?= cargo

.PHONY: run
run:
	@$(CARGO) run --quiet --locked -- $(if $(DAY),"$(DAY)")

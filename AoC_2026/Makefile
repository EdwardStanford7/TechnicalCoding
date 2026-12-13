PYTHON ?= python3
DAYS := 1 2 3 4 5 6 7 8 9 10 11

.PHONY: run
run:
	@status=0; for day in $(DAYS); do \
		printf '\n== day%s ==\n' "$$day"; \
		$(PYTHON) "day$$day.py" || status=1; \
	done; exit $$status

PROBLEMS = Unable to resolve|WARN|ERROR|Cannot open

check:
	@python3 tools/check_coverage.py
	@python3 tools/check_goals.py
	@python3 tools/check_terms.py
	@cmp downloads/startup.c ../examples/17-interrupts/startup.c
	@node tools/bit-explorer.test.cjs > /dev/null && echo "Bit explorer gives the right answers."
	quarto render > build.log 2>&1 || { tail -20 build.log; exit 1; }
	@! grep -E '$(PROBLEMS)' build.log
	@python3 tools/check_tips_stay_in_text.py
	@python3 tools/stamp_files.py --check
	@node tools/check_layout.mjs
	@rsync -a --delete _book/ ../preview/
	@echo 'Book built. All references resolve.'

preview:
	python3 tools/preview.py

.PHONY: check preview

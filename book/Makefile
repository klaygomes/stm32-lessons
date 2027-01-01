PROBLEMS = Unable to resolve|WARN|ERROR|Cannot open
SOURCE_CHECKS = check-coverage check-goals check-terms check-files check-explorer check-notes
PAGE_CHECKS = check-tips check-versions check-downloads check-layout

check:
	@$(MAKE) --no-print-directory -j6 $(SOURCE_CHECKS)
	@$(MAKE) --no-print-directory render
	@$(MAKE) --no-print-directory -j3 $(PAGE_CHECKS)
	@rsync -a --delete --exclude /pt _book/ ../preview/
	@echo 'Book built. All references resolve.'

check-coverage:
	@python3 tools/check_coverage.py
check-goals:
	@python3 tools/check_goals.py
check-terms:
	@python3 tools/check_terms.py
check-files:
	@cmp downloads/startup.c ../examples/17-interrupts/startup.c
check-notes:
	@python3 tools/check_code_notes.py
check-explorer:
	@node tools/bit-explorer.test.cjs > /dev/null && echo "Bit explorer gives the right answers."

render:
	quarto render > build.log 2>&1 || { tail -20 build.log; exit 1; }
	@! grep -E '$(PROBLEMS)' build.log

check-tips:
	@python3 tools/check_tips_stay_in_text.py
check-versions:
	@python3 tools/stamp_files.py --check
check-downloads:
	@python3 tools/check_downloads.py
check-layout:
	@node tools/check_layout.mjs

preview:
	python3 tools/preview.py

.PHONY: check preview render $(SOURCE_CHECKS) $(PAGE_CHECKS)

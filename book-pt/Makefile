PROBLEMS = Unable to resolve|WARN|ERROR|Cannot open
TOOLS = ../book/tools
SOURCE_CHECKS = check-translation check-goals check-terms
PAGE_CHECKS = check-tips check-versions check-downloads check-layout

check: localize
	@$(MAKE) --no-print-directory -j3 $(SOURCE_CHECKS)
	@$(MAKE) --no-print-directory render
	@$(MAKE) --no-print-directory -j3 $(PAGE_CHECKS)
	@mkdir -p ../preview/pt && rsync -a --delete _book/ ../preview/pt/
	@echo 'Edição em português pronta.'

localize:
	@python3 $(TOOLS)/make_downloads.py
	@python3 $(TOOLS)/localize.py
	@cat goals/*.yml > goals.yml

check-translation:
	@python3 $(TOOLS)/check_translation.py
check-goals:
	@python3 $(TOOLS)/check_goals.py
check-terms:
	@python3 $(TOOLS)/check_terms.py

render:
	quarto render > build.log 2>&1 || { tail -20 build.log; exit 1; }
	@! grep -E '$(PROBLEMS)' build.log

check-tips:
	@python3 $(TOOLS)/check_tips_stay_in_text.py
check-versions:
	@python3 $(TOOLS)/stamp_files.py --check
check-downloads:
	@python3 $(TOOLS)/check_downloads.py
check-layout:
	@node $(TOOLS)/check_layout.mjs

.PHONY: check localize render $(SOURCE_CHECKS) $(PAGE_CHECKS)

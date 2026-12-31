# Fetches ST's library and stm32f10x_conf.h from GitHub the first time, if they're missing.
LIBRARY_URL    = https://github.com/shenyiqun/STM32F10x_StdPeriph_Lib_V3.5.0.git
LIBRARY_COMMIT = 5be388fd481f7d05cadccbf29426b31629513045
LIBRARY_ROOT   = $(patsubst %/Libraries,%,$(LIBRARY))
CONF           = $(LIBRARY_ROOT)/Project/STM32F10x_StdPeriph_Template/stm32f10x_conf.h

$(filter $(LIBRARY)/%,$(SOURCES)): | $(LIBRARY) stm32f10x_conf.h

$(LIBRARY):
	@echo Fetching the library from GitHub, only this once...
	git init -q $(LIBRARY_ROOT)
	git -C $(LIBRARY_ROOT) fetch -q --depth 1 $(LIBRARY_URL) $(LIBRARY_COMMIT)
	git -C $(LIBRARY_ROOT) checkout -q FETCH_HEAD

stm32f10x_conf.h: | $(LIBRARY)
ifeq ($(OS),Windows_NT)
	copy $(subst /,\,$(CONF)) .
else
	cp $(CONF) .
endif

CXX ?= clang++
SDKROOT ?= /Library/Developer/CommandLineTools/SDKs/MacOSX15.4.sdk
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Wpedantic -O2 -isysroot $(SDKROOT)
LDFLAGS ?= -isysroot $(SDKROOT)
INCLUDES := -Icore/dictionary/include

BUILD := build

CORE_SRCS := \
	core/dictionary/src/basic_normalizer.cpp \
	core/dictionary/src/language_registry.cpp \
	core/dictionary/src/memory_catalog.cpp \
	core/dictionary/src/dict_file_loader.cpp \
	core/dictionary/src/lookup_handlers.cpp \
	core/dictionary/src/lookup_service.cpp \
	core/dictionary/src/dictionary_factory.cpp

CORE_HDRS := \
	core/dictionary/include/retranslate/domain/types.hpp \
	core/dictionary/include/retranslate/domain/ports.hpp \
	core/dictionary/include/retranslate/app/lookup_service.hpp \
	core/dictionary/include/retranslate/app/dictionary_factory.hpp \
	core/dictionary/include/retranslate/infra/basic_normalizer.hpp \
	core/dictionary/include/retranslate/infra/language_registry.hpp \
	core/dictionary/include/retranslate/infra/memory_catalog.hpp \
	core/dictionary/include/retranslate/infra/dict_file_loader.hpp \
	core/dictionary/include/retranslate/infra/lookup_handlers.hpp

CORE_OBJS := $(patsubst core/dictionary/src/%.cpp,$(BUILD)/%.o,$(CORE_SRCS))

FIXTURE := fixtures/synthetic_en_ru.dict
LANGS := config/languages.conf

.PHONY: all clean test demo

all: $(BUILD)/retranslate-lookup $(BUILD)/test_dictionary

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/%.o: core/dictionary/src/%.cpp $(CORE_HDRS) | $(BUILD)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c -o $@ $<

$(BUILD)/retranslate-lookup: cli/lookup_main.cpp $(CORE_OBJS) $(CORE_HDRS) | $(BUILD)
	$(CXX) $(CXXFLAGS) $(LDFLAGS) $(INCLUDES) -o $@ cli/lookup_main.cpp $(CORE_OBJS)

$(BUILD)/test_dictionary: tests/test_dictionary.cpp $(CORE_OBJS) $(CORE_HDRS) | $(BUILD)
	$(CXX) $(CXXFLAGS) $(LDFLAGS) $(INCLUDES) -o $@ tests/test_dictionary.cpp $(CORE_OBJS)

test: $(BUILD)/test_dictionary
	$(BUILD)/test_dictionary $(FIXTURE) $(LANGS)

demo: $(BUILD)/retranslate-lookup
	@echo "== EN→RU hello =="
	$(BUILD)/retranslate-lookup $(FIXTURE) $(LANGS) en-ru hello
	@echo "== EN→RU running =="
	$(BUILD)/retranslate-lookup $(FIXTURE) $(LANGS) en-ru running
	@echo "== EN→RU bank (exact>alias) =="
	$(BUILD)/retranslate-lookup $(FIXTURE) $(LANGS) en-ru bank
	@echo "== missing (expect exit 1) =="
	@$(BUILD)/retranslate-lookup $(FIXTURE) $(LANGS) en-ru xyzzy; \
	status=$$?; \
	if [ $$status -ne 1 ]; then \
		echo "FAIL: expected exit 1 for missing word, got $$status"; \
		exit 1; \
	fi; \
	echo "ok: missing word exited 1"

clean:
	rm -rf $(BUILD)

BUILD_DIR = build/linux-release
CLI_DIR = src/cli/
GUI_DIR = src/gui
LOGIC_DIR = src/logic
RELEASE_DIR = release
OUT_DIR = out
UNIT_TEST_SRC ?= tests/unit_tests.cpp

SRCS_CLI := $(shell find $(CLI_DIR) -name "*.cpp")
HEADERS_CLI := $(shell find $(CLI_DIR) -name "*.h")
SRCS_GUI := $(shell find $(GUI_DIR) -name "*.cpp")
HEADERS_GUI := $(shell find $(GUI_DIR) -name "*.h")
SRCS_LOGIC := $(shell find $(LOGIC_DIR) -name "*.cpp")
HEADERS_LOGIC := $(shell find $(LOGIC_DIR) -name "*.h")

release/app-cli-linux-x64: $(SRCS_CLI) $(HEADERS_CLI) $(SRCS_LOGIC) $(HEADERS_LOGIC)
	mkdir -p $(BUILD_DIR)
	cd $(BUILD_DIR) && cmake ../.. && cmake --build . --target app-cli
	mkdir -p release

release/app-gui-linux-x64: $(SRCS_GUI) $(HEADERS_GUI) $(SRCS_LOGIC) $(HEADERS_LOGIC)
	mkdir -p $(BUILD_DIR)
	cd $(BUILD_DIR) && cmake ../.. && cmake --build . --target app-gui
	mkdir -p release

$(RELEASE_DIR)/unit-tests-coverage: $(UNIT_TEST_SRC) $(SRCS_LOGIC) $(HEADERS_LOGIC)
	mkdir -p $(BUILD_DIR)
	cd $(BUILD_DIR) && cmake -DCMAKE_BUILD_TYPE=Debug \
		-DCMAKE_CXX_FLAGS="--coverage -O0 -g" \
		-DCMAKE_EXE_LINKER_FLAGS="--coverage" ../.. && \
		cmake --build . --target unit-tests-coverage
	mkdir -p $(RELEASE_DIR)
	find $(BUILD_DIR) -type f -name "unit-tests-coverage" -exec cp {} $(RELEASE_DIR)/ \;

$(OUT_DIR)/stud-unit-test-report.json: $(RELEASE_DIR)/unit-tests-coverage | $(OUT_DIR)
	@find $(BUILD_DIR) -name "*.gcda" -delete 2>/dev/null || true
	@TEST_OUTPUT=$$(./$(RELEASE_DIR)/unit-tests-coverage 2>&1 || true); \
	PASSED=$$(echo "$$TEST_OUTPUT" | grep "PASSED_COUNT:" | awk '{print $$2}'); \
	FAILED=$$(echo "$$TEST_OUTPUT" | grep "FAILED_COUNT:" | awk '{print $$2}'); \
	GCNO_FILE=$$(find $(BUILD_DIR) -name "geometry.cpp.gcno" | head -n1); \
	COVERAGE="0.00"; \
	if [ -n "$$GCNO_FILE" ]; then \
		GCOV_LOG=$$(gcov -o $$(dirname $$GCNO_FILE) "$$GCNO_FILE" 2>&1); \
		mv *.gcov $(BUILD_DIR)/ 2>/dev/null || true; \
		COVERAGE=$$(echo "$$GCOV_LOG" | grep -A 1 "geometry.cpp" | grep "Lines executed" | sed 's/.*:\([0-9.]*\)%.*/\1/'); \
	fi; \
	echo "{" > $@; \
	echo "  \"timestamp\": \"$$(date --iso-8601=seconds)\"," >> $@; \
	echo "  \"coverage\": $${COVERAGE:-0.00}," >> $@; \
	echo "  \"passed\": $${PASSED:-0}," >> $@; \
	echo "  \"failed\": $${FAILED:-0}" >> $@; \
	echo "}" >> $@

$(OUT_DIR):
	mkdir -p $(OUT_DIR)

clean:
	rm -rf build $(RELEASE_DIR) $(OUT_DIR)
	find . -maxdepth 1 -name "*.gcov" -delete

.PHONY: clean plot
BUILD_DIR = build/linux-release
RELEASE_DIR = release

$(RELEASE_DIR)/app-gui-linux-x64:
	mkdir -p $(BUILD_DIR)
	cd $(BUILD_DIR) && cmake -DCMAKE_BUILD_TYPE=Release ../.. && cmake --build . --target app-gui
	mkdir -p $(RELEASE_DIR)
	cp $(BUILD_DIR)/app-gui $(RELEASE_DIR)/app-gui-linux-x64

$(RELEASE_DIR)/unit-tests-coverage:
	mkdir -p $(BUILD_DIR)
	mkdir -p $(RELEASE_DIR)
	cd $(BUILD_DIR) && cmake -DCMAKE_BUILD_TYPE=Debug \
		-DCMAKE_CXX_FLAGS="--coverage" \
		-DCMAKE_EXE_LINKER_FLAGS="--coverage" ../.. && \
		cmake --build . --target unit-tests-coverage
	cp $(BUILD_DIR)/unit-tests-coverage $(RELEASE_DIR)/unit-tests-coverage

out/stud-unit-test-report.json: $(RELEASE_DIR)/unit-tests-coverage | out
	@find $(BUILD_DIR) -name "*.gcda" -delete 2>/dev/null || true

	@OBJ_DIR=$$(find $(BUILD_DIR) -name "geometry.cpp.gcno" -exec dirname {} \; | head -n1); \
	TEST_OUTPUT=$$(./$(RELEASE_DIR)/unit-tests-coverage 2>&1 || true); \
	PASSED=$$(echo "$$TEST_OUTPUT" | grep "PASSED_COUNT:" | awk '{print $$2}'); \
	FAILED=$$(echo "$$TEST_OUTPUT" | grep "FAILED_COUNT:" | awk '{print $$2}'); \
	COVERAGE=$$(cd $$OBJ_DIR && gcov geometry.cpp.gcno 2>/dev/null | grep "Lines executed:" | head -n1 | sed 's/.*:\([0-9.]*\)%.*/\1/'); \
	TIMESTAMP=$$(date --iso-8601=seconds); \
	echo "{" > $@; \
	echo "  \"timestamp\": \"$$TIMESTAMP\"," >> $@; \
	echo "  \"coverage\": $${COVERAGE:-0.00}," >> $@; \
	echo "  \"passed\": $${PASSED:-0}," >> $@; \
	echo "  \"failed\": $${FAILED:-0}" >> $@; \
	echo "}" >> $@

out:
	mkdir -p out

.PHONY: clean

clean:
	rm -rf build release out
	@find . -maxdepth 1 -name "*.gcov" -delete 2>/dev/null || true

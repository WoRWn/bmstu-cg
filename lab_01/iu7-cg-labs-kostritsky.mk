BUILD_DIR = release
PYTHON = python3

out/stud-unit-test-report.json: release/app-cli-linux-x64-coverage tests/test_app.py tests/data_in.json | out
	@find . -maxdepth 1 -name "*.gcov" -delete
	release/app-cli-linux-x64-coverage tests/data_in.json | $(PYTHON) tests/test_app.py > $@
	@find . -maxdepth 1 -name "*.gcov" -exec mv {} build/linux-release/ \; 2>/dev/null || true

release/main-cli.py:
	echo neOK
	exit 1

release/main-gui.py:
	echo neOK
	exit 1

release/app-cli-linux-x64:
	mkdir -p build/linux-release
	cd build/linux-release && cmake -DCMAKE_BUILD_TYPE=Release ../.. && cmake --build . --target app-cli
	mkdir -p release

release/app-gui-linux-x64:
	mkdir -p build/linux-release
	cd build/linux-release && cmake -DCMAKE_BUILD_TYPE=Release ../.. && cmake --build . --target app-gui
	mkdir -p release

release/app-cli-win-x64.exe:
	mkdir -p build/win-release
	cd build/win-release && cmake -DCMAKE_TOOLCHAIN_FILE=../../mingw-toolchain.cmake -DCMAKE_BUILD_TYPE=Release ../.. && cmake --build . --target app-cli
	mkdir -p release

release/app-gui-win-x64.exe:
	mkdir -p build/win-release
	cd build/win-release && cmake -DCMAKE_TOOLCHAIN_FILE=../../mingw-toolchain.cmake -DCMAKE_BUILD_TYPE=Release ../.. && cmake --build . --target app-gui
	mkdir -p release

release/app-cli-linux-x64-coverage:
	mkdir -p build/linux-release
	cd build/linux-release && cmake -DCMAKE_BUILD_TYPE=Release ../.. && cmake --build . --target app-cli-linux-x64-coverage
	mkdir -p release

out:
	mkdir -p out

clean:
	rm -rf build release out
	find . -maxdepth 1 -name "*.gcov" -delete
	find . -type d -name "__pycache__" -exec rm -rf {} + 2>/dev/null || true

.PHONY: clean
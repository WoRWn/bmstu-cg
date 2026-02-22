out/stud-unit-test-report.json:
	echo neOK
	exit 1

release/main-cli.py:
	echo neOK
	exit 1

release/main-gui.py:
	echo neOK
	exit 1

release/app-cli-linux-x64: build-cli-linux
	cp build/linux-release/release/app-cli-linux-x64 $@

release/app-gui-linux-x64: build-gui-linux
	cp build/linux-release/release/app-gui-linux-x64 $@

release/app-cli-win-x64: build-cli-windows
	cp build/windows-release/release/app-cli.exe $@

release/app-gui-win-x64: build-gui-windows
	cp build/windows-release/release/app-gui.exe $@

.PHONY: build-cli-linux build-gui-linux build-cli-windows build-gui-windows
.PHONY: clean

build-cli-linux:
	mkdir -p build/linux-release
	cd build/linux-release && cmake -DCMAKE_BUILD_TYPE=Release ../.. && cmake --build . --target app-cli

build-gui-linux:
	mkdir -p build/linux-release
	cd build/linux-release && cmake -DCMAKE_BUILD_TYPE=Release ../.. && cmake --build . --target app-gui

build-cli-windows:
	mkdir -p build/windows-release
	cd build/windows-release && cmake -DCMAKE_BUILD_TYPE=Release -DCMAKE_SYSTEM_NAME=Windows -G "MinGW Makefiles" ../.. && cmake --build . --target app-cli

build-gui-windows:
	mkdir -p build/windows-release
	cd build/windows-release && cmake -DCMAKE_BUILD_TYPE=Release -DCMAKE_SYSTEM_NAME=Windows -G "MinGW Makefiles" ../.. && cmake --build . --target app-gui

clean:
	rm -rf build release out
	find . -type d -name "__pycache__" -exec rm -rf {} + 2>/dev/null || true
	find . -type f -name "*.gcov" -delete 2>/dev/null || true
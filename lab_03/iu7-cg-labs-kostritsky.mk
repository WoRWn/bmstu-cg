BUILD_DIR = build/linux-release
CLI_DIR = src/cli/
GUI_DIR = src/gui
LOGIC_DIR = src/logic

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

clean:
	rm -rf build release
	find . -maxdepth 1 -name "*.gcov" -delete

.PHONY: clean

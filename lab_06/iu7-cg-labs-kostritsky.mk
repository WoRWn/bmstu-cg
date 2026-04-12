BUILD_DIR = build/linux-release
RELEASE_DIR = release

GUI_DIR = src/gui
LOGIC_DIR = src/logic

SRCS_GUI := $(shell find $(GUI_DIR) -name "*.cpp")
HEADERS_GUI := $(shell find $(GUI_DIR) -name "*.h")
SRCS_LOGIC := $(shell find $(LOGIC_DIR) -name "*.cpp")
HEADERS_LOGIC := $(shell find $(LOGIC_DIR) -name "*.h")

release/app-gui-linux-x64: $(SRCS_GUI) $(HEADERS_GUI) $(SRCS_LOGIC) $(HEADERS_LOGIC)
	mkdir -p $(BUILD_DIR)
	cd $(BUILD_DIR) && cmake ../.. && cmake --build . --target app-gui
	mkdir -p $(RELEASE_DIR)

clean:
	rm -rf build $(RELEASE_DIR)

.PHONY: clean

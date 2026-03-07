TARGET = app_gui.exe
BUILD_DIR = build
RELEASE_DIR = release

.PHONY: all clean run

all:
	@mkdir -p $(BUILD_DIR)
	@mkdir -p $(RELEASE_DIR)
	@cd $(BUILD_DIR) && cmake .. && make

run:
	@./$(RELEASE_DIR)/$(TARGET)

clean:
	@rm -rf $(BUILD_DIR)
	@rm -rf $(RELEASE_DIR)
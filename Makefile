CC=gcc
CFLAGS=-Wall

SRC_DIR=./src
BUILD_DIR=./build

SOURCE=$(SRC_DIR)/**/*.c
TARGET=main

all: compile
	@echo "[INFO]: Running $(TARGET) program."
	@echo ""
	@$(BUILD_DIR)/$(TARGET)

compile: clean
	@echo "[INFO]: Creating $(BUILD_DIR) directory."
	@mkdir $(BUILD_DIR)
	@echo "[INFO]: Compiling $(TARGET) in $(BUILD_DIR) directory."
	@$(CC) $(CFLAGS) $(SRC_DIR)/$(TARGET).c $(SOURCE) -o $(BUILD_DIR)/$(TARGET)

clean:
	@echo "[INFO]: Removing $(BUILD_DIR) directory."
	@rm -rf $(BUILD_DIR)

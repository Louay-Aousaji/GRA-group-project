# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -std=c17 -O2

# Directories
SRC_DIR = src
BUILD_DIR = build
BIN_DIR = bin

# Files
TARGET = $(BIN_DIR)/gamma_correction
SRC = $(wildcard $(SRC_DIR)/*.c)
OBJ = $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SRC))

# Default target
all: directories $(TARGET)

# Compile the target
$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

# Compile object files
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@
	
# Directories
.PHONY: directories

directories:
	@mkdir -p $(BUILD_DIR) $(BIN_DIR)

# Clean build files
.PHONY: clean

clean:
	rm -rf $(BUILD_DIR) $(BIN_DIR)

# Test target
.PHONY: test

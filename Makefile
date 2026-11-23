CC := gcc
AR := ar
CFLAGS := -std=c11 -Wall -Wextra -Wpedantic -g
CPPFLAGS := -Iinclude

SRC_DIR := src
TEST_DIR := tests
BUILD_DIR := build
LIB_DIR := lib

LIBRARY := $(LIB_DIR)/libfit.a
TEST_BIN := $(BUILD_DIR)/test_fit

SOURCES := $(wildcard $(SRC_DIR)/*.c)
OBJECTS := $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SOURCES))
DEPENDS := $(OBJECTS:.o=.d)

.PHONY: all test run clean

all: $(LIBRARY)

# Compile source files into object files
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

# Archive object files into static library
$(LIBRARY): $(OBJECTS)
	@mkdir -p $(LIB_DIR)
	$(AR) rcs $@ $^

# Build test executable
$(TEST_BIN): $(TEST_DIR)/test_fit.c $(LIBRARY)
	$(CC) $(CPPFLAGS) $(CFLAGS) $< $(LIBRARY) -o $@

# Compile tests without executing
test: $(TEST_BIN)

# Build and run tests
run: $(TEST_BIN)
	./$(TEST_BIN)

# Remove generated files
clean:
	rm -rf $(BUILD_DIR) $(LIB_DIR)

# Include automatically generated header dependencies
-include $(DEPENDS)

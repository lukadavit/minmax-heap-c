# ============================================================================
# Makefile for Social Network Post Regulation System
# Min-Max Heap Implementation
# ============================================================================

# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -O2 -g
LDFLAGS = -lm

# Directories
SRC_DIR = src
INCLUDE_DIR = include
TEST_DIR = tests
BUILD_DIR = build
BIN_DIR = bin

# Source files
SOURCES = $(SRC_DIR)/minmax_heap.c
HEADERS = $(INCLUDE_DIR)/minmax_heap.h

# Test files
TEST_SOURCES = $(TEST_DIR)/test_minmax_heap.c
PERF_SOURCES = $(TEST_DIR)/performance_test.c

# Object files
OBJECTS = $(BUILD_DIR)/minmax_heap.o

# Executables
TEST_EXEC = $(BIN_DIR)/test_minmax_heap
PERF_EXEC = $(BIN_DIR)/performance_test
DEMO_EXEC = $(BIN_DIR)/demo
COMP_EXEC = $(BIN_DIR)/comparison_test

# Default target
.PHONY: all
all: directories $(TEST_EXEC) $(PERF_EXEC) $(DEMO_EXEC)

# Create necessary directories
.PHONY: directories
directories:
	@mkdir -p $(BUILD_DIR)
	@mkdir -p $(BIN_DIR)

# Compile source files to object files
$(BUILD_DIR)/minmax_heap.o: $(SOURCES) $(HEADERS)
	@echo "Compiling min-max heap implementation..."
	$(CC) $(CFLAGS) -I$(INCLUDE_DIR) -c $(SOURCES) -o $@

# Build test executable
$(TEST_EXEC): $(OBJECTS) $(TEST_SOURCES) $(HEADERS)
	@echo "Building unit test executable..."
	$(CC) $(CFLAGS) -I$(INCLUDE_DIR) $(TEST_SOURCES) $(OBJECTS) -o $@ $(LDFLAGS)

# Build performance test executable
$(PERF_EXEC): $(OBJECTS) $(PERF_SOURCES) $(HEADERS)
	@echo "Building performance test executable..."
	$(CC) $(CFLAGS) -I$(INCLUDE_DIR) $(PERF_SOURCES) $(OBJECTS) -o $@ $(LDFLAGS)

# Build demo executable
$(DEMO_EXEC): $(OBJECTS) demo.c $(HEADERS)
	@echo "Building demo executable..."
	$(CC) $(CFLAGS) -I$(INCLUDE_DIR) demo.c $(OBJECTS) -o $@ $(LDFLAGS)

# Build comparison test executable
$(COMP_EXEC): $(OBJECTS) $(TEST_DIR)/comparison_test.c $(HEADERS) $(TEST_DIR)/comparison_structs.h
	@echo "Building comparison test executable..."
	$(CC) $(CFLAGS) -I$(INCLUDE_DIR) $(TEST_DIR)/comparison_test.c $(OBJECTS) -o $@ $(LDFLAGS)

# Run demo
.PHONY: demo
demo: $(DEMO_EXEC)
	@echo ""
	@echo "=========================================="
	@echo "Running Demonstration..."
	@echo "=========================================="
	@./$(DEMO_EXEC)

# Run unit tests
.PHONY: test
test: $(TEST_EXEC)
	@echo ""
	@echo "=========================================="
	@echo "Running Unit Tests..."
	@echo "=========================================="
	@./$(TEST_EXEC)

# Run performance tests
.PHONY: performance
performance: $(PERF_EXEC)
	@echo ""
	@echo "=========================================="
	@echo "Running Performance Tests..."
	@echo "=========================================="
	@./$(PERF_EXEC)

# Generate performance visualization graphs
.PHONY: visualize
visualize: performance
	@echo ""
	@echo "=========================================="
	@echo "Generating Performance Graphs..."
	@echo "=========================================="
	@python3 visualize.py || (echo "Error: Python3 or required packages not found." && echo "Install with: pip3 install pandas matplotlib numpy" && false)

# Generate comparison graphs for all 3 structures
.PHONY: compare
compare: $(COMP_EXEC)
	@echo ""
	@echo "=========================================="
	@echo "Running Comparison Test..."
	@echo "=========================================="
	@./$(COMP_EXEC)
	@echo ""
	@echo "=========================================="
	@echo "Generating Structure Comparison Graphs..."
	@echo "=========================================="
	@python3 visualize_comparison.py || (echo "Error: Python3 or required packages not found." && echo "Install with: pip3 install pandas matplotlib numpy" && false)

# Run all tests
.PHONY: test-all
test-all: test performance

# Clean build artifacts
.PHONY: clean
clean:
	@echo "Cleaning build artifacts..."
	@rm -rf $(BUILD_DIR) $(BIN_DIR)
	@rm -f performance_data.csv *.png

# Clean and rebuild
.PHONY: rebuild
rebuild: clean all

# Install (optional - for system-wide installation)
.PHONY: install
install: all
	@echo "Installing to /usr/local..."
	@sudo cp $(INCLUDE_DIR)/minmax_heap.h /usr/local/include/
	@sudo cp $(BUILD_DIR)/minmax_heap.o /usr/local/lib/
	@echo "Installation complete."

# Uninstall
.PHONY: uninstall
uninstall:
	@echo "Uninstalling from /usr/local..."
	@sudo rm -f /usr/local/include/minmax_heap.h
	@sudo rm -f /usr/local/lib/minmax_heap.o
	@echo "Uninstallation complete."

# Help target
.PHONY: help
help:
	@echo "=========================================="
	@echo "Social Network Min-Max Heap - Makefile"
	@echo "=========================================="
	@echo ""
	@echo "Available targets:"
	@echo "  all          - Build all executables (default)"
	@echo "  demo         - Run demonstration program"
	@echo "  test         - Run unit tests"
	@echo "  performance  - Run performance tests"
	@echo "  visualize    - Generate MinMaxHeap-only performance graphs"
	@echo "  compare      - Generate 3-structure comparison graphs"
	@echo "  test-all     - Run all tests (unit + performance)"
	@echo "  clean        - Remove build artifacts"
	@echo "  rebuild      - Clean and rebuild everything"
	@echo "  install      - Install headers and libraries system-wide"
	@echo "  uninstall    - Remove installed files"
	@echo "  help         - Show this help message"
	@echo ""
	@echo "Examples:"
	@echo "  make              # Build everything"
	@echo "  make demo         # Run demonstration"
	@echo "  make test         # Run unit tests"
	@echo "  make performance  # Run performance tests"
	@echo "  make visualize    # Generate performance graphs"
	@echo "  make clean        # Clean build files"
	@echo ""

# Debug target - print variables
.PHONY: debug
debug:
	@echo "CC       = $(CC)"
	@echo "CFLAGS   = $(CFLAGS)"
	@echo "LDFLAGS  = $(LDFLAGS)"
	@echo "SOURCES  = $(SOURCES)"
	@echo "OBJECTS  = $(OBJECTS)"
	@echo "TEST_EXEC = $(TEST_EXEC)"
	@echo "PERF_EXEC = $(PERF_EXEC)"

CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g
LDFLAGS = -lm -lrt
INCLUDES = -Iinclude
SRC_DIR = src
TEST_DIR = tests
OBJ_DIR = build
TARGET = test_maxheap
MEMORY_TARGET = test_memory
PERFORMANCE_TARGET = test_performance

# Source files
SOURCES = $(SRC_DIR)/maxheap.c
TEST_SOURCES = $(TEST_DIR)/test_maxheap.c
MEMORY_SOURCES = $(TEST_DIR)/test_memory.c
PERFORMANCE_SOURCES = $(TEST_DIR)/test_performance.c

# Object files
OBJS = $(OBJ_DIR)/maxheap.o
TEST_OBJS = $(OBJ_DIR)/test_maxheap.o
MEMORY_OBJS = $(OBJ_DIR)/test_memory.o
PERFORMANCE_OBJS = $(OBJ_DIR)/test_performance.o

all: $(OBJ_DIR) $(TARGET) $(MEMORY_TARGET) $(PERFORMANCE_TARGET)

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

$(TARGET): $(OBJS) $(TEST_OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS) $(TEST_OBJS) $(LDFLAGS)

$(MEMORY_TARGET): $(OBJS) $(MEMORY_OBJS)
	$(CC) $(CFLAGS) -o $(MEMORY_TARGET) $(OBJS) $(MEMORY_OBJS) $(LDFLAGS)

$(PERFORMANCE_TARGET): $(OBJS) $(PERFORMANCE_OBJS)
	$(CC) $(CFLAGS) -o $(PERFORMANCE_TARGET) $(OBJS) $(PERFORMANCE_OBJS) $(LDFLAGS)

$(OBJ_DIR)/maxheap.o: $(SRC_DIR)/maxheap.c include/maxheap.h
	$(CC) $(CFLAGS) $(INCLUDES) -c $(SRC_DIR)/maxheap.c -o $(OBJ_DIR)/maxheap.o

$(OBJ_DIR)/test_maxheap.o: $(TEST_DIR)/test_maxheap.c include/maxheap.h
	$(CC) $(CFLAGS) $(INCLUDES) -c $(TEST_DIR)/test_maxheap.c -o $(OBJ_DIR)/test_maxheap.o

$(OBJ_DIR)/test_memory.o: $(TEST_DIR)/test_memory.c include/maxheap.h
	$(CC) $(CFLAGS) $(INCLUDES) -c $(TEST_DIR)/test_memory.c -o $(OBJ_DIR)/test_memory.o

$(OBJ_DIR)/test_performance.o: $(TEST_DIR)/test_performance.c include/maxheap.h
	$(CC) $(CFLAGS) $(INCLUDES) -c $(TEST_DIR)/test_performance.c -o $(OBJ_DIR)/test_performance.o

clean:
	rm -rf $(OBJ_DIR) $(TARGET) $(MEMORY_TARGET) $(PERFORMANCE_TARGET)

run: $(TARGET)
	./$(TARGET)

memory: $(MEMORY_TARGET)
	./$(MEMORY_TARGET)

performance: $(PERFORMANCE_TARGET)
	./$(PERFORMANCE_TARGET)
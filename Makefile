CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g
INCLUDES = -Iinclude
SRC_DIR = src
TEST_DIR = tests
OBJ_DIR = build
TARGET = test_maxheap

# Source files
SOURCES = $(SRC_DIR)/maxheap.c
TEST_SOURCES = $(TEST_DIR)/test_maxheap.c

# Object files
OBJS = $(OBJ_DIR)/maxheap.o
TEST_OBJS = $(OBJ_DIR)/test_maxheap.o

all: $(OBJ_DIR) $(TARGET)

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

$(TARGET): $(OBJS) $(TEST_OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS) $(TEST_OBJS)

$(OBJ_DIR)/maxheap.o: $(SRC_DIR)/maxheap.c include/maxheap.h
	$(CC) $(CFLAGS) $(INCLUDES) -c $(SRC_DIR)/maxheap.c -o $(OBJ_DIR)/maxheap.o

$(OBJ_DIR)/test_maxheap.o: $(TEST_DIR)/test_maxheap.c include/maxheap.h
	$(CC) $(CFLAGS) $(INCLUDES) -c $(TEST_DIR)/test_maxheap.c -o $(OBJ_DIR)/test_maxheap.o

clean:
	rm -rf $(OBJ_DIR) $(TARGET)

run: $(TARGET)
	./$(TARGET)


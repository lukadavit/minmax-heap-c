# Social Network Content Moderation - Max Heap Implementation

## Project Overview

This project implements a **Max Heap** data structure to manage content moderation for a social network. The system prioritizes posts by risk level, allowing regulatory teams to process the most dangerous content first.

---

## Problem Statement

A social network receives billions of posts daily. A bot scans posts and assigns risk levels. The regulatory team has **limited storage capacity** and must:
- Store posts with the highest risk levels
- Process the riskiest posts first
- Handle capacity overflow by removing lowest-risk posts

---

## Data Structure Choice: Max Heap

### Why Max Heap?
- **O(1)** access to maximum risk post
- **O(log K)** insertion and extraction
- **Cache-friendly** array-based implementation
- Optimal for priority queue operations

### Complexity Analysis

| Operation | Time Complexity| Space Complexity|
|-----------|----------------|------------------|
| `create()` | O(1)          | O(K)             |
| `insert()` | O(log K)      | O(1)             |
| `extractMax()` | O(log K)  | O(1)             |
| `getMax()` | O(1)          | O(1)             |
| `deleteMin()` | O(K)       | O(1)             |
| `getMin()` | O(K)          | O(1)             |
| `isEmpty()`| O(1)          | O(1)             |
| `isFull()` | O(1)          | O(1)             |

**Overall:** O(N log K) for processing N posts with capacity K

---

## Project Structure

```
.
├── docs/              # Documentation and session reports
├── include/           # Header files
│   └── maxheap.h
├── src/               # Source implementation
│   └── maxheap.c
├── tests/             # Unit tests
│   └── test_maxheap.c
├── build/             # Compiled object files (generated)
├── Makefile           # Build configuration
├── .gitignore         # Git ignore rules
└── README.md          # This file
```


## Building the Project

### Compile
```bash
make
```

### Run Tests
```bash
make run
```

### Clean Build Files
```bash
make clean
```

---

## Implementation Details

### Data Structures

```c
typedef struct {
    int id;
    void* risk;  // Generic pointer for flexible risk types
} Post;

typedef struct {
    Post posts[MAX_CAPACITY];
    unsigned int indexMin;  // Index of minimum risk post
    unsigned int size;      // Current number of posts
} MaxHeap;
```

### Key Features

1. **Array-based Implementation**: Uses implicit tree structure with index arithmetic
   - Parent: `⌊(i-1)/2⌋`
   - Left child: `2i + 1`
   - Right child: `2i + 2`

2. **Minimum Tracking**: Maintains `indexMin` to efficiently handle capacity overflow

3. **Generic Risk Type**: Uses `void*` to support different risk representations

### Algorithms

#### HeapifyUp (after insertion)
Bubbles up element to maintain heap property:
```
while element > parent:
    swap element with parent
    move up
```

#### HeapifyDown (after extraction)
Sinks down element to maintain heap property:
```
while element < largest child:
    swap element with largest child
    move down
```

---

## Testing

### Test Coverage

The test suite includes 8 comprehensive unit tests:

1. **Test 1**: `create()` - Verify initialization
2. **Test 2**: `insert()` single element
3. **Test 3**: `insert()` multiple elements
4. **Test 4**: `extractMax()` functionality
5. **Test 5**: `getMin()` / `deleteMin()` operations
6. **Test 6**: Capacity management
7. **Test 7**: Edge cases (identical risks, zero risk)
8. **Test 8**: Heap property verification

### Running Tests

```bash
make run
```

Expected output:
```
=== Running MaxHeap Unit Tests ===

Test 1: create() ... PASSED
Test 2: insert() - Single Element ... PASSED
Test 3: insert() - Multiple Elements ... PASSED
...
=== All Tests PASSED ===
```

---

## API Reference

### Core Operations

#### `MaxHeap create()`
Creates and initializes an empty heap.

#### `void insert(MaxHeap* heap, Post post)`
Inserts a post into the heap. Maintains heap property.
- **Precondition**: `size < MAX_CAPACITY`

#### `Post extractMax(MaxHeap* heap)`
Removes and returns the highest risk post.
- **Precondition**: `size > 0`

#### `Post getMax(MaxHeap* heap)`
Returns the highest risk post without removing it.
- **Precondition**: `size > 0`

#### `void deleteMin(MaxHeap* heap)`
Removes the lowest risk post (for capacity management).
- **Precondition**: `size > 0`

#### `Post getMin(MaxHeap* heap)`
Returns the lowest risk post without removing it.
- **Precondition**: `size > 0`

#### `bool isEmpty(MaxHeap* heap)`
Checks if the heap is empty.

#### `bool isFull(MaxHeap* heap)`
Checks if the heap has reached maximum capacity.

---



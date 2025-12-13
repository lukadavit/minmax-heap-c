# Social Network Post Regulation System

## Min-Max Heap Implementation in C

Date: Dec 04, 2025  
**Language:** C (C11 Standard)

---

## Overview

This project implements a **Min-Max Heap** data structure in C to solve the social network regulation problem. The system efficiently manages a stream of risky posts, allowing a regulatory team to process the highest-risk content first while maintaining a fixed storage capacity.

The implementation is based on the requirements and specifications developed through a series of problem-solving sessions for the L3 Informatique course (2025-2026) at the university.

### Problem Statement

A social network needs to regulate billions of posts published daily. A bot scans the network and assigns risk levels to posts. The regulatory team has limited storage capacity and must prioritize processing the riskiest posts first. This system provides an efficient data structure to:

- Store up to **K** posts (limited capacity)
- Access the **highest-risk** post in constant time O(1)
- Access the **lowest-risk** post in constant time O(1)
- Insert new posts in logarithmic time O(log K)
- Extract posts efficiently in logarithmic time O(log K)

---

## Features

### Data Structure: Min-Max Heap

A Min-Max Heap is a complete binary tree where:

- **Even levels** (0, 2, 4...) are MAX levels: parent ≥ children
- **Odd levels** (1, 3, 5...) are MIN levels: parent ≤ children
- The **root** (level 0) contains the maximum element
- The **root's children** (level 1) contain the minimum element

### Implementation Details

- **Array-based representation** for optimal memory efficiency and cache performance
- **No pointer overhead** compared to tree-based implementations
- **Fixed capacity** matching the problem's "limited storage" constraint
- **Well-commented code** with extensive documentation
- **Comprehensive test suite** with 66 unit tests (100% pass rate)
- **Performance benchmarks** to validate theoretical complexity

---

## Project Structure

```
social_network_project/
├── include/
│   └── minmax_heap.h          # Header file with function declarations
├── src/
│   └── minmax_heap.c          # Implementation of min-max heap
├── tests/
│   ├── test_minmax_heap.c     # Unit tests (66 test cases)
│   ├── performance_test.c     # Performance benchmarks
│   └── comparison_structs.h   # BST and MaxHeap for comparison
├── docs/
│   ├── 1_complexity_analysis.md              # Theoretical complexity analysis
│   ├── 2_correction_tests_design.md          # Test design documentation
│   ├── 3_c_test_validation.md                # Test implementation guide
│   ├── 4_performance_evaluation.md           # Performance evaluation strategy
│   ├── 5_experimental_validation_protocol.md # Experimental validation protocol
│   ├── 6_relating_tests_to_complexity.md     # Relating tests to complexity
│   ├── 7_comparison_structures.md            # BST vs MaxHeap vs MinMaxHeap
│   ├── 8_complexity_performance_explanation.md # Detailed analysis
│   └── 9_project_summary.md                  # Quick reference summary
├── build/                     # Object files (generated)
├── bin/                       # Executables (generated)
├── visualize.py               # MinMaxHeap performance graphs
├── visualize_comparison.py    # 3-structure comparison graphs
├── Makefile                   # Build automation
└── README.md                  # This file
```

---

## Required Functions

The implementation provides all required functions as specified:

| Function       | Time Complexity | Description                         |
|:-------------- |:--------------- |:----------------------------------- |
| `create(K)`    | O(1)            | Create heap with capacity K         |
| `isEmpty()`    | O(1)            | Check if heap is empty              |
| `isFull()`     | O(1)            | Check if heap is at capacity        |
| `getSize()`    | O(1)            | Get current number of posts         |
| `getMax()`     | O(1)            | Get highest-risk post (no removal)  |
| `getMin()`     | O(1)            | Get lowest-risk post (no removal)   |
| `insert(post)` | O(log K)        | Insert a new post                   |
| `extractMax()` | O(log K)        | Remove and return highest-risk post |
| `extractMin()` | O(log K)        | Remove and return lowest-risk post  |

### Additional Utility Functions

- `destroyHeap()` - Free allocated memory
- `printHeap()` - Debug visualization
- `verifyHeapProperty()` - Validate heap invariants

---

## Building the Project

### Prerequisites

- **GCC compiler** (version 11 or later)
- **GNU Make**
- **Linux/Unix environment** (tested on Ubuntu 22.04)

### Compilation

```bash
# Build everything (default target)
make

# Build and run demonstration
make demo

# Build and run unit tests
make test

# Build and run performance tests
make performance

# Generate MinMaxHeap-only performance graphs
make visualize

# Generate 3-structure comparison graphs (BST vs MaxHeap vs MinMaxHeap)
make compare

# Run all tests
make test-all

# Clean build artifacts
make clean

# Rebuild from scratch
make rebuild
```

---

## Running the Program

### Demonstration Program

The demonstration program shows the min-max heap in action with realistic scenarios:

```bash
make demo
```

**What it demonstrates:**

- Basic operations (create, insert, getMax, getMin, extractMax, extractMin)
- Capacity management and replacement strategy
- Processing a stream of posts
- Real-world social network content moderation

This is the **best way to see how the system works** without diving into test code.

### Unit Tests

The unit test suite validates correctness through 66 comprehensive test cases:

```bash
make test
```

**Test Coverage:**

- ✓ Basic operations (create, isEmpty, isFull, getSize)
- ✓ Insertion (single and multiple elements)
- ✓ Retrieval (getMax, getMin)
- ✓ Extraction (extractMax, extractMin)
- ✓ Capacity management
- ✓ Edge cases (identical risks, single element, zero risk)
- ✓ Negative risk values
- ✓ Extreme values (near DBL_MAX, DBL_MIN)
- ✓ Worst-case insertion scenarios (ascending/descending)
- ✓ Stress test (1000 elements)
- ✓ Mixed operations
- ✓ Heap property verification after every operation

**Expected Output:**

```
Tests Passed: 66
Tests Failed: 0
Total Tests:  66
Success Rate: 100.0%
```

### Performance Tests

Performance benchmarks validate the theoretical complexity analysis:

```bash
make performance
```

**Tests Include:**

- `insert()` performance across varying heap sizes
- `extractMax()` and `extractMin()` performance
- `getMax()` and `getMin()` constant-time verification
- Overall system performance O(N log K)
- Worst-case scenario analysis

---

## Performance Visualization

The project includes Python scripts to generate graphs comparing experimental results with theoretical complexity:

```bash
make visualize
```

This generates performance graphs for the MinMaxHeap implementation.

### Structure Comparison

To compare all 3 data structures (BST vs Max Heap vs Min-Max Heap):

```bash
make compare
```

This generates 6 comparison PNG graphs:

- **comparison_insert_time.png** - Insert operation comparison
- **comparison_getmin_time.png** - GetMin comparison (critical difference!)
- **comparison_getmax_time.png** - GetMax comparison  
- **comparison_space.png** - Space complexity comparison
- **comparison_overview.png** - Complete overview with complexity table
- **comparison_winner_table.png** - Summary showing Min-Max Heap as winner

**Requirements:** Python 3 with pandas, matplotlib, numpy

See `VISUALIZATION_GUIDE.md` for detailed information.

## Complexity Analysis

### Individual Operations

| Operation      | Best Case | Average Case | Worst Case |
|:-------------- |:--------- |:------------ |:---------- |
| `create(K)`    | Θ(1)      | Θ(1)         | Θ(1)       |
| `getMax()`     | Θ(1)      | Θ(1)         | Θ(1)       |
| `getMin()`     | Θ(1)      | Θ(1)         | Θ(1)       |
| `insert()`     | Θ(1)      | Θ(log K)     | Θ(log K)   |
| `extractMax()` | Θ(1)      | Θ(log K)     | Θ(log K)   |
| `extractMin()` | Θ(1)      | Θ(log K)     | Θ(log K)   |

### Overall System

Processing **N** posts with heap capacity **K**:

**Time Complexity:** O(N log K)

This is optimal for the problem, as it allows processing millions of posts efficiently while maintaining only the top K riskiest posts in memory.

**Space Complexity:** O(K)

---

## Documentation

Detailed documentation is provided in the `docs/` directory:

1. **Complexity Analysis** - Mathematical derivation of time and space complexities
2. **Correction Tests Design** - Specification of test cases and validation strategy
3. **C Test Validation** - Implementation details of the test suite
4. **Performance Evaluation** - Strategy for measuring and validating performance
5. **Experimental Validation Protocol** - Step-by-step procedure to validate theoretical complexity

---

## Usage Example

```c
#include "minmax_heap.h"

int main() {
    // Create a heap with capacity for 100 posts
    MinMaxHeap *heap = create(100);

    // Insert posts
    Post p1 = {.id = 1, .risk = 75.5};
    Post p2 = {.id = 2, .risk = 42.0};
    Post p3 = {.id = 3, .risk = 90.3};

    insert(heap, p1);
    insert(heap, p2);
    insert(heap, p3);

    // Get maximum risk post (without removal)
    Post maxPost;
    if (getMax(heap, &maxPost)) {
        printf("Highest risk: %.2f (ID: %lu)\n", maxPost.risk, maxPost.id);
    }

    // Extract and process the highest risk post
    Post extracted;
    if (extractMax(heap, &extracted)) {
        printf("Processing post %lu with risk %.2f\n", 
               extracted.id, extracted.risk);
    }

    // Clean up
    destroyHeap(&heap);

    return 0;
}
```

---

## Key Design Decisions

1. **Array-based implementation** - Chosen for memory efficiency, cache locality, and simplicity over pointer-based trees
2. **Min-Max Heap over Max Heap** - Provides O(1) access to both minimum and maximum, essential for the capacity management strategy
3. **Fixed capacity** - Matches the problem's "limited storage" constraint and enables efficient array allocation
4. **Comprehensive error handling** - All functions validate inputs and provide meaningful error messages
5. **Extensive testing** - 66 unit tests plus performance benchmarks ensure correctness and efficiency

---

## Performance Characteristics

Based on experimental validation:

- **Insertion rate:** ~1-2 μs per insert for heaps up to 100,000 elements
- **Extraction rate:** ~1-3 μs per extract for heaps up to 100,000 elements
- **Access time:** ~0.001 μs for getMax/getMin (constant, independent of size)
- **Scalability:** Confirmed O(N log K) behavior for processing large post streams

---

## References

This implementation is based on the Min-Max Heap data structure described in:

> Atkinson, M. D., et al. "Min-Max Heaps and Generalized Priority Queues." *Communications of the ACM*, vol. 29, no. 10, 1986, pp. 996-1000.

---

## 



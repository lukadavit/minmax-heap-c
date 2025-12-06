# C Code Test Validation



## 1. Introduction

This document describes the C code implementation of the correction tests designed for the Min-Max Heap data structure. It serves as a bridge between the theoretical test design outlined in `2_correction_tests_design.md` and the concrete implementation in `tests/test_minmax_heap.c`. The purpose is to demonstrate how the C code effectively validates the correctness and robustness of the heap implementation.

As per the project guidelines from session 3, the tests are written in C and are designed to be executed automatically via the `Makefile` [1].

## 2. Test Suite Implementation

The test suite is implemented in the file `tests/test_minmax_heap.c`. It includes a `main` function that acts as a test runner, calling a series of test functions, each corresponding to a specific test case from the design document.

A simple assertion framework is used to check conditions and report outcomes:

- A `printTestResult(const char *testName, bool passed)` function is used to provide clear, readable output for each assertion, indicating whether a test passed or failed.
- Global counters, `tests_passed` and `tests_failed`, track the results to provide a final summary.

### Key Implementation Feature: `verifyHeapProperty()`

A crucial part of the validation is the `verifyHeapProperty()` function. This function iterates through the heap and checks two conditions for every node `i`:

1. **If `i` is on a MAX level (even):** `heap[i] >= heap[children(i)]`
2. **If `i` is on a MIN level (odd):** `heap[i] <= heap[children(i)]`

This function is called after every heap-modifying operation (like `insert` and `extract`) in the test suite to programmatically guarantee that the fundamental invariants of the Min-Max Heap are never violated.

## 3. Mapping Design to Code

The following table demonstrates the direct mapping from the designed test cases to the implemented C functions in `test_minmax_heap.c`.

| Test Case from Design Document                   | Corresponding C Function                                                                            | Validation Logic in Code                                                                                                                                                                                                                                                                                                                                                                                          |
|:------------------------------------------------ |:--------------------------------------------------------------------------------------------------- |:----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| **Test 1: `create()`**                           | `test_create()`                                                                                     | Asserts that `create(10)` returns a valid heap pointer with `capacity=10` and `size=0`. Asserts that `create(0)` and `create(-5)` return `NULL`.                                                                                                                                                                                                                                                                  |
| **Test 2: `isEmpty()`, `isFull()`, `getSize()`** | `test_isEmpty_isFull()`, `test_getSize()`                                                           | Creates a heap of a small capacity, then checks the return values of these functions at various stages: empty, partially full, completely full, and after an extraction.                                                                                                                                                                                                                                          |
| **Test 3: `insert()`**                           | `test_insert_single()`, `test_insert_multiple()`                                                    | Inserts one or more elements and asserts that the size is correct. Crucially, it calls `verifyHeapProperty()` after insertions to confirm heap integrity. It also uses `getMax()` and `getMin()` to check if the extreme values are in the correct positions.                                                                                                                                                     |
| **Test 4: `getMax()` and `getMin()`**            | `test_getMax()`, `test_getMin()`                                                                    | Calls the functions on an empty heap and asserts they return `false`. After insertions, it asserts that the correct min/max values are returned and that the heap size remains unchanged.                                                                                                                                                                                                                         |
| **Test 5: `extractMax()` and `extractMin()`**    | `test_extractMax()`, `test_extractMin()`                                                            | Populates a heap, then calls the extraction functions. It asserts that the returned post has the expected risk value, the size is decremented, and `verifyHeapProperty()` returns `true`.                                                                                                                                                                                                                         |
| **Test 6: Edge Cases**                           | `test_capacity_management()`, `test_identical_risks()`, `test_single_element()`, `test_zero_risk()` | - **Capacity:** Fills a heap, asserts `insert()` fails, then performs the `extractMin`/`insert` replacement strategy. <br> - **Identical Risks:** Inserts duplicate values and calls `verifyHeapProperty()`. <br> - **Single Element:** Tests all `get` and `extract` functions on a heap with one post. <br> - **Zero Risk:** Inserts a post with risk 0 and verifies it is correctly identified as the minimum. |
| **Test 7: Stress Test**                          | `test_large_heap()`                                                                                 | Creates a heap of size 1000, fills it with random values, and calls `verifyHeapProperty()`. It then extracts all elements using `extractMax()` and asserts that the extracted values are in sorted (descending) order.                                                                                                                                                                                            |
| **Test 8: Negative Risk Values**                 | `test_negative_risk()`                                                                              | Inserts posts with negative risk values (-100, -50, -10, 0, 25). Verifies heap property is maintained, `getMax()` returns 25.0, `getMin()` returns -100.0, and extractions work correctly.                                                                                                                                                                                                                        |
| **Test 9: Extreme Values**                       | `test_extreme_values()`                                                                             | Tests with near `DBL_MAX` (1e308) and `DBL_MIN` (-1e308) values plus tiny values (1e-308). Verifies correct ordering and heap property with extreme floating-point values.                                                                                                                                                                                                                                        |
| **Test 10: Worst-Case Insertions**               | `test_descending_insertion()`, `test_ascending_insertion()`                                         | Tests worst-case patterns: 100 elements in descending order (each new element is minimum) and ascending order (each new element is maximum). Verifies heap property after algorithmic stress.                                                                                                                                                                                                                     |

## 4. How to Run the Tests

The tests are compiled and run using the provided `Makefile`.

1. **Compile the test suite:**
   
   ```bash
   make test
   ```
   
   This command first compiles the `minmax_heap.c` source into an object file and then links it with `test_minmax_heap.c` to create an executable at `bin/test_minmax_heap`.

2. **Run the tests:**
   The `make test` command automatically executes the compiled test program. The output will clearly show the results of each individual test and a final summary.

## 5. Conclusion

The C implementation of the correction tests provides a concrete and automated validation of the Min-Max Heap data structure. By systematically testing each function against its specification and verifying the core heap invariants after every modification, the test suite ensures a high degree of confidence in the correctness of the implementation. The direct mapping from the design document to the code ensures that all specified scenarios are covered.

---

### References

[1] Davitadze, L. & Younes Louaye, B. "Session 3 Report: Regulation of a Social Network." *Problem Solving with Algorithms*, Nov 27, 2025.

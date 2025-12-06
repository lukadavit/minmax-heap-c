# Design of Correction Tests for Min-Max Heap



## 1. Introduction

This document outlines the design of correction tests for the Min-Max Heap data structure, as specified in the requirements for the social network regulation problem. The test strategy was collectively designed during session 3 to ensure the implementation is robust, correct, and handles all expected scenarios and edge cases [1].

The primary goal of these tests is to validate that each function of the Min-Max Heap behaves according to its formal specification, including pre-conditions, post-conditions, and the maintenance of heap invariants.

## 2. Test Strategy

The chosen strategy is **unit testing**. Each function of the `minmax_heap.h` interface will be tested individually and in combination to verify its correctness. A dedicated test suite, `test_minmax_heap.c`, will be implemented to automate this process. The suite will track the number of passed and failed tests and report a summary at the end of execution.

A key component of the test strategy is the `verifyHeapProperty()` utility function. This function will be called after any operation that modifies the heap (e.g., `insert`, `extractMax`, `extractMin`) to programmatically confirm that the Min-Max Heap invariants are never violated.

## 3. Test Cases Design

The following test cases have been designed to cover the functionality of the Min-Max Heap. These tests progress from basic operations to more complex scenarios.

### Test Case 1: `create()`

- **Objective:** Verify that the heap is initialized correctly.
- **Actions:**
  1. Call `create(K)` with a valid positive capacity (e.g., 10).
  2. Call `create(0)` and `create(-5)` with invalid capacities.
- **Verification:**
  - For valid capacity, check that `heap` is not NULL, `capacity == K`, `size == 0`, and the `posts` array is allocated.
  - For invalid capacities, check that the function returns `NULL`.

### Test Case 2: `isEmpty()`, `isFull()`, `getSize()`

- **Objective:** Verify the correctness of status-reporting functions.
- **Actions:**
  1. Create a heap of capacity 3.
  2. Check status (`isEmpty`, `isFull`, `getSize`).
  3. Insert one element and check status again.
  4. Insert two more elements to fill the heap and check status.
  5. Extract one element and check status.
- **Verification:**
  - Initially: `isEmpty` is true, `isFull` is false, `size` is 0.
  - With one element: `isEmpty` is false, `isFull` is false, `size` is 1.
  - When full: `isEmpty` is false, `isFull` is true, `size` is 3.
  - After extraction: `isEmpty` is false, `isFull` is false, `size` is 2.

### Test Case 3: `insert()`

- **Objective:** Verify that single and multiple insertions work correctly and maintain the heap property.
- **Actions:**
  1. Insert a single element into an empty heap.
  2. Insert a series of elements with varying risks (e.g., `[30, 50, 20, 80, 40, 10, 90]`).
- **Verification:**
  - Check that `size` is updated correctly after each insertion.
  - After each insertion, call `verifyHeapProperty()` to ensure the heap is still valid.
  - After multiple insertions, use `getMax()` and `getMin()` to confirm that the highest and lowest risk posts are in their correct positions.

### Test Case 4: `getMax()` and `getMin()`

- **Objective:** Verify that the functions return the correct posts without modifying the heap.
- **Actions:**
  1. Attempt to get max/min from an empty heap.
  2. Insert several elements.
  3. Call `getMax()` and `getMin()`.
- **Verification:**
  - On an empty heap, the functions should return `false`.
  - The functions should return the posts with the absolute maximum and minimum risk values.
  - The `size` of the heap should remain unchanged after the calls.

### Test Case 5: `extractMax()` and `extractMin()`

- **Objective:** Verify that the functions remove and return the correct posts, and that the heap property is restored.
- **Actions:**
  1. Populate a heap with a set of elements.
  2. Call `extractMax()` and check the returned post and the new size.
  3. Call `verifyHeapProperty()`.
  4. Call `extractMin()` and check the returned post and the new size.
  5. Call `verifyHeapProperty()`.
- **Verification:**
  - The returned post must have the highest (for `extractMax`) or lowest (for `extractMin`) risk in the heap before the operation.
  - The `size` of the heap must be decremented by 1.
  - The heap must remain valid after the operation.

### Test Case 6: Edge Cases

- **Objective:** Ensure the heap behaves correctly in special situations.
- **Actions & Verification:**
  1. **Capacity Management:** Fill the heap to capacity and verify `isFull()` is true. Attempting to `insert()` should fail. Then, `extractMin()` and `insert()` a new, higher-risk post to validate the replacement strategy.
  2. **Identical Risks:** Insert multiple posts with the same risk value. Verify that the heap property is maintained and that extractions work as expected.
  3. **Single Element Operations:** Create a heap with one element. Verify that `getMax()`, `getMin()`, `extractMax()`, and `extractMin()` all work correctly and leave the heap empty.
  4. **Zero Risk:** Insert a post with a risk of 0. Verify it is correctly identified as the minimum.

### Test Case 7: Stress Test

- **Objective:** Verify the heap's stability and correctness under a heavy load.
- **Actions:**
  1. Create a large heap (e.g., capacity of 1000).
  2. Insert 1000 posts with random risk values.
  3. Continuously call `extractMax()` until the heap is empty.
- **Verification:**
  - The heap property must be maintained after all insertions.
  - The sequence of posts extracted must be in descending order of risk.

### Test Case 8: Negative Risk Values

- **Objective:** Verify the heap correctly handles negative risk values.
- **Actions:**
  1. Create a heap with mixed positive, negative, and zero risk values (e.g., `[-100, -50, -10, 0, 25]`).
  2. Call `verifyHeapProperty()` to validate the heap structure.
  3. Call `getMax()` and `getMin()` to check the extreme values.
  4. Perform `extractMax()` and `extractMin()` operations.
- **Verification:**
  - The heap property must be maintained with negative values.
  - `getMax()` should return the highest value (25.0).
  - `getMin()` should return the lowest value (-100.0).
  - Extractions must return the correct values and maintain heap integrity.

### Test Case 9: Extreme Values (Near DBL_MAX/DBL_MIN)

- **Objective:** Verify the heap handles extreme double values correctly.
- **Actions:**
  1. Insert posts with very large (1e308), very small (-1e308), and tiny (1e-308, -1e-308) risk values.
  2. Call `verifyHeapProperty()`.
  3. Extract all elements and verify ordering.
- **Verification:**
  - The heap must correctly store and compare extreme floating-point values.
  - `getMax()` should return the largest value (1e308).
  - `getMin()` should return the smallest value (-1e308).
  - All elements must be extractable in correct descending order.

### Test Case 10: Worst-Case Insertion Scenarios

- **Objective:** Test the heap under worst-case insertion patterns that stress the bubble-up algorithm.
- **Actions:**
  1. **Descending Order:** Insert 100 elements in descending order (100, 99, 98, ..., 1). Each new element becomes a new minimum, forcing maximum bubble-up operations.
  2. **Ascending Order:** Insert 100 elements in ascending order (1, 2, 3, ..., 100). Each new element becomes a new maximum, also stressing the algorithm.
  3. After each scenario, call `verifyHeapProperty()`.
- **Verification:**
  - The heap property must be maintained after all insertions.
  - `getMax()` should return 100.0 in both cases.
  - `getMin()` should return 1.0 in both cases.
  - These tests confirm correct behavior under algorithmic worst-case conditions.

## 4. Conclusion

This comprehensive set of correction tests is designed to rigorously validate the Min-Max Heap implementation. By covering standard operations, edge cases, and stress conditions, these tests will provide strong confidence in the correctness and reliability of the code, ensuring it meets the formal specifications defined for the project.

---

### References

[1] Davitadze, L. & Younes Louaye, B. "Session 3 Report: Regulation of a Social Network." *Problem Solving with Algorithms*, Nov 27, 2025.

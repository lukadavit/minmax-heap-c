# Performance Evaluation Strategy



## 1. Introduction

This document outlines the strategy for evaluating the performance of the Min-Max Heap implementation. While correction tests validate *what* the code does (correctness), performance evaluation measures *how well* it does it (efficiency). The goal is to experimentally confirm that the implementation's performance aligns with the theoretical complexity analysis derived in `1_complexity_analysis.md`.

This evaluation plan was discussed during session 4, focusing on designing a protocol to validate the theoretical complexity analysis through empirical measurements [1].

## 2. Performance Metrics

The primary metric for performance evaluation will be **execution time**. We will measure the average time taken to perform key operations on the heap. The measurements will be conducted for varying heap sizes to observe how the execution time scales with the input size (K).

Secondary metrics include:

- **CPU Instructions:** A more fine-grained measure of the work done by the processor.
- **Cache Performance:** Analyzing cache hit/miss rates to confirm the benefits of the array-based implementation.

For this project, we will focus on execution time, as it is the most direct indicator of real-world performance and is sufficient to validate the Big-O complexity.

## 3. Evaluation Approach

The evaluation will be conducted by a dedicated performance testing program, `tests/performance_test.c`. This program will systematically execute heap operations under controlled conditions and record their execution times.

### 3.1. Timing Mechanism

To achieve high-precision timing, we will use the `gettimeofday()` function available in `<sys/time.h>`. This function provides microsecond-level resolution, which is essential for accurately measuring very fast operations.

```c
double getCurrentTime() {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return tv.tv_sec * 1000000.0 + tv.tv_usec;
}
```

### 3.2. Test Structure

For each operation being tested (e.g., `insert`, `extractMax`), the performance test will:

1. **Isolate the Operation:** The test will be designed to measure the time of the target operation as accurately as possible, minimizing the influence of other code (e.g., data generation, loops).
2. **Average Over Multiple Runs:** To smooth out anomalies caused by system noise or other processes, each operation will be executed many times in a loop. The total time will then be divided by the number of iterations to get a stable average.
3. **Vary Input Size (K):** The tests will be run for a range of heap capacities (K), for example, `[100, 1000, 10000, 100000]`. This is the most critical step for validating the theoretical complexity.

## 4. Performance Evaluation for Each Operation

### 4.1. `insert()`, `extractMax()`, `extractMin()` - O(log K)

- **Objective:** To demonstrate that the execution time of these operations grows logarithmically with the heap size K.
- **Method:**
  1. For each size `K` in a predefined set of sizes:
  2. Create a heap of capacity `K` and fill it with random data.
  3. Measure the average time `T` to perform the operation (e.g., `insert`).
  4. Calculate the ratio `T / log₂(K)`.
- **Expected Outcome:** The ratio `T / log₂(K)` should remain relatively constant across different values of `K`. A constant ratio provides strong evidence for O(log K) complexity.

### 4.2. `getMax()`, `getMin()` - O(1)

- **Objective:** To demonstrate that the execution time of these operations is constant and does not depend on the heap size K.
- **Method:**
  1. For each size `K` in a predefined set of sizes:
  2. Create a heap of capacity `K` and fill it.
  3. Measure the average time `T` to perform the operation (e.g., `getMax`).
- **Expected Outcome:** The execution time `T` should remain constant, regardless of the value of `K`. Minor fluctuations are expected, but there should be no upward trend as K increases.

### 4.3. Overall System - O(N log K)

- **Objective:** To validate the complexity of processing a large stream of N posts.
- **Method:**
  1. Fix `N` (e.g., 1,000,000) and vary `K` (e.g., 100, 1000, 10000).
  2. For each `K`, simulate the full process of handling `N` posts using the replacement strategy (if post > min, extract min and insert).
  3. Measure the total time `T`.
  4. Calculate the ratio `T / (N * log₂(K))`.
- **Expected Outcome:** The ratio should remain relatively constant, confirming the O(N log K) complexity.

## 5. Conclusion

This performance evaluation strategy provides a clear and systematic way to experimentally validate the theoretical complexity of the Min-Max Heap. By measuring execution times for key operations across a range of input sizes and analyzing the results against the expected growth rates (constant, logarithmic), we can gain strong confidence that our implementation is not only correct but also efficient and scalable as predicted by the theory.

---

### References

[1] TD1, Team 1.5. "Session 4 Report: Regulation of a Social Network." *Problem Solving with Algorithms*, Dec 2025.

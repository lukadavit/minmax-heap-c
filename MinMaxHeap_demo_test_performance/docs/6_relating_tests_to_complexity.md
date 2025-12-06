# Relating Code Tests to Theoretical Complexity



## 1. Introduction

This document establishes the direct relationship between the C code tests implemented in `tests/performance_test.c` and the theoretical complexity analysis presented in `1_complexity_analysis.md`. The goal is to demonstrate how the experimental results validate (or potentially refute) the mathematical predictions about the algorithm's performance.

This relationship is critical for understanding that theoretical analysis and empirical testing are two complementary approaches to understanding algorithm performance. Theory provides predictions based on mathematical models, while experiments provide real-world confirmation under actual execution conditions.

## 2. Theoretical Foundation

The theoretical complexity analysis established the following predictions:

| Operation      | Theoretical Complexity | Mathematical Basis                         |
|:-------------- |:---------------------- |:------------------------------------------ |
| `insert()`     | **O(log K)**           | Height of complete binary tree = ⌊log₂(K)⌋ |
| `extractMax()` | **O(log K)**           | Trickle-down path ≤ height of tree         |
| `extractMin()` | **O(log K)**           | Trickle-down path ≤ height of tree         |
| `getMax()`     | **O(1)**               | Direct array access at index 0             |
| `getMin()`     | **O(1)**               | Direct comparison of indices 1 and 2       |
| **System**     | **O(N log K)**         | N posts × O(log K) per operation           |

These predictions are based on the structure of the Min-Max Heap and the algorithms used to maintain the heap property.

## 3. Experimental Validation Methodology

The performance tests measure the **actual execution time** of operations for different input sizes and compare the results against the theoretical predictions. The key technique is to calculate the **ratio** of execution time to the theoretical growth function.

### 3.1. Validating O(log K) Complexity

**Theoretical Prediction:** If an operation has O(log K) complexity, then as K increases, the execution time T should grow proportionally to log₂(K).

**Experimental Approach:**

1. Measure the average time `T(K)` for the operation at various heap sizes `K`.
2. Calculate the ratio `R(K) = T(K) / log₂(K)`.
3. **Validation Criterion:** If the operation truly has O(log K) complexity, the ratio `R(K)` should remain approximately constant across different values of `K`.

**Mathematical Justification:**

If `T(K) = c × log₂(K) + lower-order terms`, then:

`R(K) = T(K) / log₂(K) = c + (lower-order terms / log₂(K))`

As `K` grows large, the lower-order terms become negligible, and `R(K)` converges to the constant `c`.

**Code Implementation:**

In `performance_test.c`, the `test_insert_performance()`, `test_extractMax_performance()`, and `test_extractMin_performance()` functions implement this methodology. For example:

```c
for (int s = 0; s < numSizes; s++) {
    int K = sizes[s];
    // ... create and populate heap ...

    double startTime = getCurrentTime();
    // ... perform operation many times ...
    double endTime = getCurrentTime();

    double avgTime = (endTime - startTime) / numOperations;
    double logK = log2(K);
    double ratio = avgTime / logK;  // This is R(K)

    printf("%-12d %-15.3f %-15.2f %-15.3f\n", K, avgTime, logK, ratio);
}
```

The output table displays `K`, `avgTime`, `log₂(K)`, and the crucial **ratio**. A stable ratio confirms O(log K).

### 3.2. Validating O(1) Complexity

**Theoretical Prediction:** If an operation has O(1) complexity, the execution time should be constant, independent of the heap size K.

**Experimental Approach:**

1. Measure the average time `T(K)` for the operation at various heap sizes `K`.
2. **Validation Criterion:** The time `T(K)` should remain constant (within a small margin of error) as `K` increases.

**Code Implementation:**

The `test_get_performance()` function measures `getMax()` and `getMin()` for different heap sizes and displays the times. A flat line (no upward trend) confirms O(1).

```c
for (int s = 0; s < numSizes; s++) {
    int K = sizes[s];
    // ... create and fill heap ...

    double startTime = getCurrentTime();
    for (int i = 0; i < numOps; i++) {
        getMax(heap, &p);  // Repeated calls
    }
    double endTime = getCurrentTime();
    double avgMaxTime = (endTime - startTime) / numOps;

    printf("%-12d %-20.3f ...\n", K, avgMaxTime);
}
```

### 3.3. Validating O(N log K) System Complexity

**Theoretical Prediction:** Processing N posts with a heap of capacity K should take time proportional to `N × log₂(K)`.

**Experimental Approach:**

1. For various combinations of `N` and `K`, simulate the full post-processing workflow.
2. Measure the total time `T(N, K)`.
3. Calculate the ratio `R(N, K) = T(N, K) / (N × log₂(K))`.
4. **Validation Criterion:** The ratio should remain approximately constant across different `(N, K)` pairs.

**Code Implementation:**

The `test_system_performance()` function simulates processing N posts:

```c
for (int t = 0; t < numCases; t++) {
    int N = testCases[t].N;
    int K = testCases[t].K;

    double startTime = getCurrentTime();

    for (int i = 0; i < N; i++) {
        // Simulate post arrival and insertion/replacement logic
        if (!isFull(heap)) {
            insert(heap, newPost);
        } else {
            // Replace minimum if new post is riskier
            getMin(heap, &minPost);
            if (newPost.risk > minPost.risk) {
                extractMin(heap, &minPost);
                insert(heap, newPost);
            }
        }
    }

    double endTime = getCurrentTime();
    double totalTime = (endTime - startTime) / 1000.0;  // ms
    double nLogK = N * log2(K);
    double ratio = totalTime / nLogK;  // This is R(N, K)

    printf("%-10d %-10d %-15.2f %-15.0f %-15.6f\n", 
           N, K, totalTime, nLogK, ratio);
}
```

## 4. Interpreting the Results

### 4.1. Confirming the Theory

If the experimental results show:

- **Constant ratios** for O(log K) operations → Theory is confirmed
- **Constant times** for O(1) operations → Theory is confirmed
- **Constant ratio** for O(N log K) system → Theory is confirmed

This provides strong empirical evidence that the implementation behaves as predicted by the theoretical model.

### 4.2. Detecting Deviations

If the experimental results show:

- **Linearly increasing ratios** for an O(log K) operation → Actual complexity might be O(K) or O(K log K)
- **Increasing times** for an O(1) operation → Implementation error or hidden dependency on K
- **Non-constant ratio** for O(N log K) system → Unexpected bottleneck or algorithmic issue

Such deviations would require:

1. **Code review** to identify implementation bugs
2. **Algorithm re-analysis** to check if the theoretical model is correct
3. **Profiling** to identify unexpected performance bottlenecks

## 5. Example Interpretation

Suppose the `test_insert_performance()` produces the following output:

| Size (K) | Time (μs) | log₂(K) | Time/log₂(K) |
|:-------- |:--------- |:------- |:------------ |
| 100      | 1.85      | 6.64    | 0.279        |
| 1000     | 2.76      | 9.97    | 0.277        |
| 10000    | 3.68      | 13.29   | 0.277        |
| 100000   | 4.61      | 16.61   | 0.278        |

**Analysis:** The ratio `Time/log₂(K)` remains very close to 0.278 across all heap sizes. This is a **constant ratio**, which confirms that the `insert()` operation has **O(log K)** complexity, exactly as predicted by the theory.

If instead the ratio had been `[0.1, 0.2, 0.4, 0.8]` (doubling each time), it would suggest the actual complexity is closer to O(K) rather than O(log K), indicating a problem with the implementation or the theoretical model.

## 6. Conclusion

The performance tests in `performance_test.c` are designed to directly validate the theoretical complexity analysis by:

1. Measuring execution times for varying input sizes
2. Calculating ratios that isolate the growth function
3. Checking if these ratios match the theoretical predictions (constant for O(log K) and O(N log K), flat for O(1))

This approach creates a clear, quantitative link between the abstract mathematical analysis and the concrete behavior of the running code. It is the gold standard for validating algorithm implementations and ensuring that theory and practice align.

---

### References

No external references for this document; it synthesizes the theoretical analysis from `1_complexity_analysis.md` and the experimental methodology from `5_experimental_validation_protocol.md`.

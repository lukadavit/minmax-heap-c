# Protocol for Experimental Validation of Theoretical Complexity

## 1. Objective

This document specifies the experimental protocol designed to validate the theoretical complexity analysis of the Min-Max Heap implementation. The primary goal is to establish a clear, repeatable procedure for relating the C code tests to the theoretical complexity models (O(1), O(log K), and O(N log K)). This protocol was designed as part of the tasks for session 4 [1].

## 2. Experimental Setup

### 2.1. Data Generation

- All test data (post risks) will be generated using the `rand()` function.
- A fixed seed, `srand(42)`, will be used to ensure that the sequence of random numbers is identical for every test run. This makes the experiments deterministic and repeatable.

## 3. Validation Protocol

The validation protocol consists of executing the `performance_test` program and analyzing its output. The program is designed to test each key operation and print the results in a format that is easy to analyze.

### Step 1: Compile and Run the Performance Suite

Execute the following command in the terminal:

```bash
make performance
```

This command compiles all necessary files and runs the `bin/performance_test` executable. The program will output several tables, one for each performance test.

### Step 2: Analyze the Output for O(log K) Operations

**Operations:** `insert()`, `extractMax()`, `extractMin()`

**Procedure:**

1. Examine the output tables for these three operations.

2. Each table will have columns for `Size (K)`, `Time (μs)`, `log₂(K)`, and the ratio `Time/log₂(K)`.
   
   | Size (K) | Time (μs) | log₂(K) | Time/log₂(K) |
   |:-------- |:--------- |:------- |:------------ |
   | 100      | ...       | 6.64    | ...          |
   | 1000     | ...       | 9.97    | ...          |
   | 10000    | ...       | 13.29   | ...          |
   | 100000   | ...       | 16.61   | ...          |

3. **Validation Criterion:** The theoretical complexity of O(log K) is validated if the values in the **`Time/log₂(K)`** column remain within a small, relatively constant range. A perfect constant is not expected due to system noise and cache effects, but the values should not show a clear upward or downward trend as `K` increases.

### Step 3: Analyze the Output for O(1) Operations

**Operations:** `getMax()`, `getMin()`

**Procedure:**

1. Examine the output table for these two operations.

2. The table will have columns for `Size (K)`, `getMax() Time (μs)`, and `getMin() Time (μs)`.
   
   | Size (K) | getMax() Time (μs) | getMin() Time (μs) |
   |:-------- |:------------------ |:------------------ |
   | 100      | ...                | ...                |
   | 1000     | ...                | ...                |
   | 10000    | ...                | ...                |
   | 100000   | ...                | ...                |

3. **Validation Criterion:** The theoretical complexity of O(1) is validated if the values in the **`getMax() Time (μs)`** and **`getMin() Time (μs)`** columns remain constant, regardless of the heap size `K`. They should not increase as `K` grows.

### Step 4: Analyze the Output for O(N log K) System Performance

**Operation:** Full system simulation of processing N posts.

**Procedure:**

1. Examine the output table for the system performance test.

2. The table will have columns for `N`, `K`, `Time (ms)`, `N*log₂(K)`, and the ratio `Time/(N*log₂K)`.
   
   | N      | K    | Time (ms) | N*log₂(K) | Time/(N*log₂K) |
   |:------ |:---- |:--------- |:--------- |:-------------- |
   | 100000 | 100  | ...       | 664386    | ...            |
   | 100000 | 1000 | ...       | 996578    | ...            |
   | 500000 | 100  | ...       | 3321928   | ...            |
   | 500000 | 1000 | ...       | 4982892   | ...            |

3. **Validation Criterion:** The theoretical complexity of O(N log K) is validated if the values in the **`Time/(N*log₂K)`** column remain relatively constant across different combinations of `N` and `K`.

## 4. Interpretation of Results

- **Confirmation:** If the ratios calculated in the protocol remain constant (within an acceptable margin of error, e.g., +/- 20%), the experimental results confirm the theoretical complexity analysis.
- **Deviation:** If the ratios show a clear trend (e.g., increasing linearly), it would indicate a deviation from the theoretical model. This would require a code review to identify potential performance bugs or an incorrect theoretical analysis. For example, if an O(log K) operation shows a linearly increasing ratio `T/log(K)`, its actual complexity might be closer to O(K).

This protocol provides a robust and straightforward method for linking the implemented C code tests directly to the theoretical complexity models, thereby fulfilling the final requirement of the project.

---

### References

[1] TD1, Team 1.5. "Session 4 Report: Regulation of a Social Network." *Problem Solving with Algorithms*, Dec 2025.

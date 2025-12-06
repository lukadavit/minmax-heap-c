# Complexity Analysis for the Social Network Regulation System



## 1. Introduction

This document provides a detailed theoretical complexity analysis for the data structure chosen to solve the social network regulation problem. The primary goal is to store a limited number of high-risk posts and efficiently process the riskiest ones first. Based on the requirements analysis from project sessions 1 and 2, the selected data structure is a **Min-Max Heap** implemented with an array [1].

This analysis was collectively discussed and validated by the project team during session 3, ensuring its soundness and relevance to the problem statement [2].

## 2. Key Parameters for Complexity Analysis

The performance of the system is primarily dependent on two key parameters, as identified in session 2:

- **K**: The maximum **capacity** of the storage system. This represents the fixed number of posts the regulatory team can manage at any given time.
- **N**: The total number of incoming **posts** from the network that need to be processed or evaluated by the system. In a real-world scenario, N is significantly larger than K (N >> K).

All complexity calculations will be expressed in terms of these parameters.

## 3. Complexity of Min-Max Heap Operations

The Min-Max Heap was chosen for its efficiency in handling priority queue operations that require access to both the minimum and maximum elements. The array-based implementation offers excellent memory efficiency and cache performance [3].

The following table summarizes the validated time and space complexities for each required operation.

| Operation      | Time Complexity | Space Complexity | Justification                                                                                                                                                 |
|:-------------- |:--------------- |:---------------- |:------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| `create(K)`    | **Θ(1)**        | **O(K)**         | Allocates a contiguous block of memory for K posts and initializes a few variables. This is a constant-time operation.                                        |
| `isEmpty()`    | **Θ(1)**        | **O(1)**         | Involves a single comparison of the `size` variable to zero.                                                                                                  |
| `isFull()`     | **Θ(1)**        | **O(1)**         | Involves a single comparison of the `size` variable to the `capacity`.                                                                                        |
| `getSize()`    | **Θ(1)**        | **O(1)**         | Returns the value of the `size` variable directly.                                                                                                            |
| `getMax()`     | **Θ(1)**        | **O(1)**         | The maximum element is always at the root (index 0) of the heap, allowing for direct access.                                                                  |
| `getMin()`     | **Θ(1)**        | **O(1)**         | The minimum element is always one of the two children of the root (index 1 or 2). Finding it requires at most one comparison.                                 |
| `insert(post)` | **O(log K)**    | **O(1)**         | In the worst case, a new element must be "bubbled up" from a leaf to the root. The number of levels in the heap is `h = log₂(K)`, so the path is logarithmic. |
| `extractMax()` | **O(log K)**    | **O(1)**         | The last element is moved to the root, and then "trickled down" to its correct position. This path is at most the height of the heap, `h = log₂(K)`.          |
| `extractMin()` | **O(log K)**    | **O(1)**         | The minimum element is removed, the last element takes its place, and is then "trickled down" to restore the heap property, a logarithmic operation.          |

## 4. Mathematical Derivation for Logarithmic Complexity

The logarithmic complexity of `insert`, `extractMax`, and `extractMin` stems from the structure of the complete binary tree used to represent the heap.

> A complete binary tree with **K** nodes has a height **h = ⌊log₂(K)⌋**. The number of operations (comparisons and swaps) required to restore the heap property is directly proportional to this height.

- **For `insert()`**: The `bubbleUp` procedure traverses from a leaf node upwards towards the root. The maximum number of swaps is equal to the height of the tree, `h`. Therefore, the complexity is **O(h) = O(log K)**.

- **For `extractMax()` and `extractMin()`**: The `trickleDown` procedure traverses from a node downwards towards a leaf. The maximum path length is the height of the tree, `h`. At each level, a constant number of comparisons are made to find the correct child/grandchild to swap with. The total complexity is therefore **O(h) = O(log K)**.

## 5. Overall System Complexity

To process a stream of **N** posts with a heap of capacity **K**, the following logic is applied for each incoming post:

1. If the heap is not full (`!isFull()`), the new post is inserted. This happens for the first K posts.
2. If the heap is full, the new post's risk is compared to the minimum risk in the heap (`getMin()`).
3. If the new post is riskier, the minimum element is removed (`extractMin()`) and the new post is inserted (`insert()`).

The complexity for processing one post in the worst case (when the heap is full and the new post must be inserted) is:

`T(one_post) = T(getMin) + T(extractMin) + T(insert) = O(1) + O(log K) + O(log K) = O(log K)`

Therefore, the total time complexity to process all **N** posts is:

**T(N, K) = N * O(log K) = O(N log K)**

This analysis confirms that the Min-Max Heap provides an efficient and scalable solution for the social network regulation problem.

---

### References

[1] TD1, Team 1.5. "Session 2 Report: Regulation of a Social Network." *Problem Solving with Algorithms*, Nov 20, 2025.

[2] Davitadze, L. & Younes Louaye, B. "Session 3 Report: Regulation of a Social Network." *Problem Solving with Algorithms*, Nov 27, 2025.

[3] Atkinson, M. D., et al. "Min-Max Heaps and Generalized Priority Queues." *Communications of the ACM*, vol. 29, no. 10, 1986, pp. 996-1000.

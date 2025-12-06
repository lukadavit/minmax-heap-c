#ifndef MINMAX_HEAP_H
#define MINMAX_HEAP_H

#include <stdbool.h>

/**
 * @file minmax_heap.h
 * @brief Min-Max Heap implementation for Social Network Post Regulation
 * 
 * This header defines a Min-Max Heap data structure designed to efficiently
 * manage risky posts in a social network regulation system. The heap allows
 * constant-time access to both the maximum and minimum risk posts, with
 * logarithmic insertion and extraction operations.
 * 
 * A Min-Max Heap is a complete binary tree where:
 * - Nodes at even levels (0, 2, 4...) are "max levels" - greater than descendants
 * - Nodes at odd levels (1, 3, 5...) are "min levels" - smaller than descendants
 * - Root (level 0) contains the maximum element
 * - Root's children (level 1) contain the minimum element
 */

/* ============================================================================
 * TYPE DEFINITIONS
 * ============================================================================ */

/**
 * @struct Post
 * @brief Represents a social media post with risk assessment
 * 
 * Each post has a unique identifier and a risk score. The risk score
 * determines the priority for regulation team processing.
 */
typedef struct {
    unsigned long id;      /**< Unique post identifier */
    double risk;          /**< Risk level (higher = more dangerous) */
} Post;

/**
 * @struct MinMaxHeap
 * @brief Array-based Min-Max Heap structure
 * 
 * This structure maintains posts in a min-max heap order, allowing
 * efficient access to both highest and lowest risk posts.
 */
typedef struct {
    Post *posts;          /**< Dynamic array storing posts */
    int size;            /**< Current number of posts in heap */
    int capacity;        /**< Maximum capacity (K) */
} MinMaxHeap;

/* ============================================================================
 * CORE FUNCTIONS (Required by specification)
 * ============================================================================ */

/**
 * @brief Create a new min-max heap with specified capacity
 * 
 * Allocates memory for a heap that can store up to K posts. The heap
 * is initially empty.
 * 
 * @param K Maximum capacity of the heap (must be > 0)
 * @return Pointer to newly created MinMaxHeap, or NULL on failure
 * 
 * Time Complexity: O(1)
 * Space Complexity: O(K)
 * 
 * @pre K > 0
 * @post Returns heap with size=0, capacity=K, or NULL on allocation failure
 */
MinMaxHeap* create(int K);

/**
 * @brief Check if heap is empty
 * 
 * @param heap Pointer to the heap
 * @return true if heap contains no elements, false otherwise
 * 
 * Time Complexity: O(1)
 * 
 * @pre heap != NULL
 * @post Returns true iff size == 0
 */
bool isEmpty(MinMaxHeap *heap);

/**
 * @brief Check if heap is at full capacity
 * 
 * @param heap Pointer to the heap
 * @return true if heap is at maximum capacity, false otherwise
 * 
 * Time Complexity: O(1)
 * 
 * @pre heap != NULL
 * @post Returns true iff size == capacity
 */
bool isFull(MinMaxHeap *heap);

/**
 * @brief Get current number of posts in heap
 * 
 * @param heap Pointer to the heap
 * @return Current size of the heap
 * 
 * Time Complexity: O(1)
 * 
 * @pre heap != NULL
 * @post Returns current size value
 */
int getSize(MinMaxHeap *heap);

/**
 * @brief Get the post with maximum risk (without removal)
 * 
 * In a min-max heap, the maximum element is always at the root (index 0).
 * 
 * @param heap Pointer to the heap
 * @param result Pointer to store the maximum post
 * @return true if successful, false if heap is empty
 * 
 * Time Complexity: O(1)
 * 
 * @pre heap != NULL && result != NULL && !isEmpty(heap)
 * @post result contains the post at index 0, heap unchanged
 */
bool getMax(MinMaxHeap *heap, Post *result);

/**
 * @brief Get the post with minimum risk (without removal)
 * 
 * In a min-max heap, the minimum element is one of the root's children
 * (at index 1 or 2, whichever exists and is smaller).
 * 
 * @param heap Pointer to the heap
 * @param result Pointer to store the minimum post
 * @return true if successful, false if heap is empty
 * 
 * Time Complexity: O(1)
 * 
 * @pre heap != NULL && result != NULL && !isEmpty(heap)
 * @post result contains the minimum post, heap unchanged
 */
bool getMin(MinMaxHeap *heap, Post *result);

/**
 * @brief Insert a new post into the heap
 * 
 * Adds a post to the heap and restores the min-max heap property
 * by bubbling up the element to its correct position.
 * 
 * @param heap Pointer to the heap
 * @param post Post to insert
 * @return true if successful, false if heap is full
 * 
 * Time Complexity: O(log K) where K is capacity
 * 
 * @pre heap != NULL && !isFull(heap)
 * @post size increases by 1, min-max heap property maintained
 */
bool insert(MinMaxHeap *heap, Post post);

/**
 * @brief Extract and remove the post with maximum risk
 * 
 * Removes the root element (maximum) and restores the min-max heap
 * property by moving the last element to root and bubbling down.
 * 
 * @param heap Pointer to the heap
 * @param result Pointer to store the extracted post
 * @return true if successful, false if heap is empty
 * 
 * Time Complexity: O(log K) where K is capacity
 * 
 * @pre heap != NULL && result != NULL && !isEmpty(heap)
 * @post size decreases by 1, result contains max post, heap property maintained
 */
bool extractMax(MinMaxHeap *heap, Post *result);

/**
 * @brief Extract and remove the post with minimum risk
 * 
 * Removes the minimum element (one of root's children) and restores
 * the min-max heap property.
 * 
 * @param heap Pointer to the heap
 * @param result Pointer to store the extracted post
 * @return true if successful, false if heap is empty
 * 
 * Time Complexity: O(log K) where K is capacity
 * 
 * @pre heap != NULL && result != NULL && !isEmpty(heap)
 * @post size decreases by 1, result contains min post, heap property maintained
 */
bool extractMin(MinMaxHeap *heap, Post *result);

/* ============================================================================
 * UTILITY FUNCTIONS (Helper functions for implementation)
 * ============================================================================ */

/**
 * @brief Destroy heap and free all allocated memory
 * 
 * @param heap Pointer to pointer to heap (will be set to NULL)
 * 
 * Time Complexity: O(1)
 * 
 * @pre heap != NULL
 * @post All memory freed, *heap set to NULL
 */
void destroyHeap(MinMaxHeap **heap);

/**
 * @brief Print heap contents for debugging
 * 
 * @param heap Pointer to the heap
 * 
 * Time Complexity: O(K)
 * 
 * @pre heap != NULL
 */
void printHeap(MinMaxHeap *heap);

/**
 * @brief Verify min-max heap property is maintained
 * 
 * Used for testing and debugging to ensure heap invariants hold.
 * 
 * @param heap Pointer to the heap
 * @return true if heap property is valid, false otherwise
 * 
 * Time Complexity: O(K)
 * 
 * @pre heap != NULL
 */
bool verifyHeapProperty(MinMaxHeap *heap);

#endif /* MINMAX_HEAP_H */

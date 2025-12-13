#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "../include/minmax_heap.h"

/**
 * @file minmax_heap.c
 * @brief Implementation of Min-Max Heap for Social Network Post Regulation
 * 
 * This file implements a min-max heap data structure where:
 * - Even levels (0, 2, 4...) are MAX levels
 * - Odd levels (1, 3, 5...) are MIN levels
 * - Root contains maximum element
 * - Children of root contain minimum element
 * 
 * ============================================================================
 * Min-Max Heap Structure (Array-based representation)
 * ============================================================================
 * 
 *                        [0] MAX (root = maximum)
 *                       /   \
 *                    [1]     [2]   MIN level (minimum is at [1] or [2])
 *                   /  \     /  \
 *                [3]   [4] [5]  [6]  MAX level
 *               / \   / \
 *            [7][8] [9][10]          MIN level
 * 
 * Array index formula:
 *   - Parent of i: (i - 1) / 2
 *   - Left child of i: 2 * i + 1
 *   - Right child of i: 2 * i + 2
 *   - Level of i: floor(log2(i + 1))
 * 
 * Key Operations:
 *   - insert(): Add at end, bubbleUp to restore property
 *   - extractMax(): Remove root, move last to root, trickleDown
 *   - extractMin(): Remove min child, move last there, trickleDown
 * 
 * ============================================================================
 */

/* ============================================================================
 * HELPER FUNCTIONS - Index Calculations
 * ============================================================================ */

/**
 * @brief Calculate parent index in heap array
 * @param i Current index
 * @return Parent index
 */
static inline int parent(int i) {
    return (i - 1) / 2;
}

/**
 * @brief Calculate left child index in heap array
 * @param i Current index
 * @return Left child index
 */
static inline int leftChild(int i) {
    return 2 * i + 1;
}

/**
 * @brief Calculate right child index in heap array
 * @param i Current index
 * @return Right child index
 */
static inline int rightChild(int i) {
    return 2 * i + 2;
}

/**
 * @brief Calculate level of a node in the heap
 * @param i Node index
 * @return Level number (0-indexed, root is level 0)
 */
static inline int level(int i) {
    return (int)floor(log2(i + 1));
}

/**
 * @brief Check if a node is at a min level
 * @param i Node index
 * @return true if at min level (odd level), false otherwise
 */
static inline bool isMinLevel(int i) {
    return (level(i) % 2) == 1;
}

/**
 * @brief Check if a node is at a max level
 * @param i Node index
 * @return true if at max level (even level), false otherwise
 */
static inline bool isMaxLevel(int i) {
    return (level(i) % 2) == 0;
}

/* ============================================================================
 * HELPER FUNCTIONS - Heap Operations
 * ============================================================================ */

/**
 * @brief Swap two posts in the heap
 * @param a Pointer to first post
 * @param b Pointer to second post
 */
static void swap(Post *a, Post *b) {
    Post temp = *a;
    *a = *b;
    *b = temp;
}

/**
 * @brief Find index of smallest child or grandchild
 * @param heap Pointer to the heap
 * @param i Index of current node
 * @return Index of smallest descendant, or -1 if no children
 */
static int findMinDescendant(MinMaxHeap *heap, int i) {
    int left = leftChild(i);
    int right = rightChild(i);
    
    // No children
    if (left >= heap->size) {
        return -1;
    }
    
    int minIdx = left;
    double minRisk = heap->posts[left].risk;
    
    // Check right child
    if (right < heap->size && heap->posts[right].risk < minRisk) {
        minIdx = right;
        minRisk = heap->posts[right].risk;
    }
    
    // Check grandchildren of left child
    int leftLeft = leftChild(left);
    int leftRight = rightChild(left);
    
    if (leftLeft < heap->size && heap->posts[leftLeft].risk < minRisk) {
        minIdx = leftLeft;
        minRisk = heap->posts[leftLeft].risk;
    }
    
    if (leftRight < heap->size && heap->posts[leftRight].risk < minRisk) {
        minIdx = leftRight;
        minRisk = heap->posts[leftRight].risk;
    }
    
    // Check grandchildren of right child
    if (right < heap->size) {
        int rightLeft = leftChild(right);
        int rightRight = rightChild(right);
        
        if (rightLeft < heap->size && heap->posts[rightLeft].risk < minRisk) {
            minIdx = rightLeft;
            minRisk = heap->posts[rightLeft].risk;
        }
        
        if (rightRight < heap->size && heap->posts[rightRight].risk < minRisk) {
            minIdx = rightRight;
            minRisk = heap->posts[rightRight].risk;
        }
    }
    
    return minIdx;
}

/**
 * @brief Find index of largest child or grandchild
 * @param heap Pointer to the heap
 * @param i Index of current node
 * @return Index of largest descendant, or -1 if no children
 */
static int findMaxDescendant(MinMaxHeap *heap, int i) {
    int left = leftChild(i);
    int right = rightChild(i);
    
    // No children
    if (left >= heap->size) {
        return -1;
    }
    
    int maxIdx = left;
    double maxRisk = heap->posts[left].risk;
    
    // Check right child
    if (right < heap->size && heap->posts[right].risk > maxRisk) {
        maxIdx = right;
        maxRisk = heap->posts[right].risk;
    }
    
    // Check grandchildren of left child
    int leftLeft = leftChild(left);
    int leftRight = rightChild(left);
    
    if (leftLeft < heap->size && heap->posts[leftLeft].risk > maxRisk) {
        maxIdx = leftLeft;
        maxRisk = heap->posts[leftLeft].risk;
    }
    
    if (leftRight < heap->size && heap->posts[leftRight].risk > maxRisk) {
        maxIdx = leftRight;
        maxRisk = heap->posts[leftRight].risk;
    }
    
    // Check grandchildren of right child
    if (right < heap->size) {
        int rightLeft = leftChild(right);
        int rightRight = rightChild(right);
        
        if (rightLeft < heap->size && heap->posts[rightLeft].risk > maxRisk) {
            maxIdx = rightLeft;
            maxRisk = heap->posts[rightLeft].risk;
        }
        
        if (rightRight < heap->size && heap->posts[rightRight].risk > maxRisk) {
            maxIdx = rightRight;
            maxRisk = heap->posts[rightRight].risk;
        }
    }
    
    return maxIdx;
}

/**
 * @brief Bubble up element at min level
 * @param heap Pointer to the heap
 * @param i Index to start bubbling from
 * 
 * Algorithm:
 * =========
 * When a new element is inserted at a MIN level, two scenarios can occur:
 * 
 * Scenario 1: Element is LARGER than its parent (at MAX level)
 *   - The element violates the MAX level property of its parent
 *   - Swap with parent, then continue bubbling up through MAX levels
 *   - Compare with grandparent (also MAX level), swap if larger
 * 
 * Scenario 2: Element is SMALLER or equal to its parent
 *   - The element belongs on a MIN level
 *   - Bubble up through MIN levels by comparing with grandparent
 *   - Swap if smaller than grandparent (also MIN level)
 * 
 * Why grandparent? Because grandparent is at the same "type" of level
 * (both MIN or both MAX), so we compare within the same constraint.
 */
static void bubbleUpMin(MinMaxHeap *heap, int i) {
    /*
     * Step 1: Check if current element should be on a MAX level instead.
     * This happens when element at MIN level is LARGER than its parent
     * (which is at a MAX level). If so, they're swapped.
     */
    if (i > 0) {
        int p = parent(i);
        if (heap->posts[i].risk > heap->posts[p].risk) {
            /* Element is larger than parent - swap to MAX level */
            swap(&heap->posts[i], &heap->posts[p]);
            i = p;  /* Now we're at a MAX level, continue bubbling */
            
            /*
             * Step 1b: Continue bubbling up through MAX levels.
             * Compare with grandparent (also MAX level) and swap if larger.
             */
            while (i > 2) {  /* i > 2 ensures grandparent exists */
                int gp = parent(parent(i));  /* Grandparent index */
                if (heap->posts[i].risk > heap->posts[gp].risk) {
                    swap(&heap->posts[i], &heap->posts[gp]);
                    i = gp;
                } else {
                    break;  /* Heap property satisfied */
                }
            }
            return;
        }
    }
    
    /*
     * Step 2: Element belongs on MIN level - bubble up through MIN levels.
     * Compare with grandparent (also MIN level) and swap if SMALLER.
     */
    while (i > 2) {  /* i > 2 ensures grandparent exists */
        int gp = parent(parent(i));  /* Grandparent index */
        if (heap->posts[i].risk < heap->posts[gp].risk) {
            swap(&heap->posts[i], &heap->posts[gp]);
            i = gp;
        } else {
            break;  /* Heap property satisfied */
        }
    }
}

/**
 * @brief Bubble up element at max level
 * @param heap Pointer to the heap
 * @param i Index to start bubbling from
 */
static void bubbleUpMax(MinMaxHeap *heap, int i) {
    // Check if we need to swap with parent (which is at min level)
    if (i > 0) {
        int p = parent(i);
        if (heap->posts[i].risk < heap->posts[p].risk) {
            swap(&heap->posts[i], &heap->posts[p]);
            // Now continue bubbling up at min levels
            i = p;
            
            // Bubble up through min levels (compare with grandparent)
            while (i > 2) {
                int gp = parent(parent(i));
                if (heap->posts[i].risk < heap->posts[gp].risk) {
                    swap(&heap->posts[i], &heap->posts[gp]);
                    i = gp;
                } else {
                    break;
                }
            }
            return;
        }
    }
    
    // Bubble up through max levels (compare with grandparent)
    while (i > 2) {
        int gp = parent(parent(i));
        if (heap->posts[i].risk > heap->posts[gp].risk) {
            swap(&heap->posts[i], &heap->posts[gp]);
            i = gp;
        } else {
            break;
        }
    }
}

/**
 * @brief Bubble up element to restore heap property after insertion
 * @param heap Pointer to the heap
 * @param i Index to start bubbling from
 */
static void bubbleUp(MinMaxHeap *heap, int i) {
    if (i == 0) return;  // Root, nothing to do
    
    if (isMinLevel(i)) {
        bubbleUpMin(heap, i);
    } else {
        bubbleUpMax(heap, i);
    }
}

/**
 * @brief Trickle down element at min level
 * @param heap Pointer to the heap
 * @param i Index to start trickling from
 */
static void trickleDownMin(MinMaxHeap *heap, int i) {
    while (leftChild(i) < heap->size) {
        int m = findMinDescendant(heap, i);
        
        if (m == -1) break;
        
        if (heap->posts[m].risk < heap->posts[i].risk) {
            swap(&heap->posts[m], &heap->posts[i]);
            
            // If m is a grandchild, check parent constraint
            if (m > rightChild(i)) {  // m is a grandchild
                int p = parent(m);
                if (heap->posts[m].risk > heap->posts[p].risk) {
                    swap(&heap->posts[m], &heap->posts[p]);
                }
                i = m;
            } else {
                break;  // m is a child, done
            }
        } else {
            break;
        }
    }
}

/**
 * @brief Trickle down element at max level
 * @param heap Pointer to the heap
 * @param i Index to start trickling from
 */
static void trickleDownMax(MinMaxHeap *heap, int i) {
    while (leftChild(i) < heap->size) {
        int m = findMaxDescendant(heap, i);
        
        if (m == -1) break;
        
        if (heap->posts[m].risk > heap->posts[i].risk) {
            swap(&heap->posts[m], &heap->posts[i]);
            
            // If m is a grandchild, check parent constraint
            if (m > rightChild(i)) {  // m is a grandchild
                int p = parent(m);
                if (heap->posts[m].risk < heap->posts[p].risk) {
                    swap(&heap->posts[m], &heap->posts[p]);
                }
                i = m;
            } else {
                break;  // m is a child, done
            }
        } else {
            break;
        }
    }
}

/**
 * @brief Trickle down element to restore heap property after deletion
 * @param heap Pointer to the heap
 * @param i Index to start trickling from
 */
static void trickleDown(MinMaxHeap *heap, int i) {
    if (isMinLevel(i)) {
        trickleDownMin(heap, i);
    } else {
        trickleDownMax(heap, i);
    }
}

/* ============================================================================
 * CORE FUNCTIONS IMPLEMENTATION
 * ============================================================================ */

/**
 * Create a new min-max heap with specified capacity
 * Complexity: O(1)
 */
MinMaxHeap* create(int K) {
    // Validate input
    if (K <= 0) {
        fprintf(stderr, "Error: Capacity must be positive\n");
        return NULL;
    }
    
    // Allocate heap structure
    MinMaxHeap *heap = (MinMaxHeap*)malloc(sizeof(MinMaxHeap));
    if (heap == NULL) {
        fprintf(stderr, "Error: Failed to allocate heap structure\n");
        return NULL;
    }
    
    // Allocate array for posts
    heap->posts = (Post*)malloc(K * sizeof(Post));
    if (heap->posts == NULL) {
        fprintf(stderr, "Error: Failed to allocate posts array\n");
        free(heap);
        return NULL;
    }
    
    // Initialize fields
    heap->size = 0;
    heap->capacity = K;
    
    return heap;
}

/**
 * Check if heap is empty
 * Complexity: O(1)
 */
bool isEmpty(MinMaxHeap *heap) {
    if (heap == NULL) {
        fprintf(stderr, "Error: Heap is NULL\n");
        return true;
    }
    return heap->size == 0;
}

/**
 * Check if heap is full
 * Complexity: O(1)
 */
bool isFull(MinMaxHeap *heap) {
    if (heap == NULL) {
        fprintf(stderr, "Error: Heap is NULL\n");
        return false;
    }
    return heap->size == heap->capacity;
}

/**
 * Get current size of heap
 * Complexity: O(1)
 */
int getSize(MinMaxHeap *heap) {
    if (heap == NULL) {
        fprintf(stderr, "Error: Heap is NULL\n");
        return -1;
    }
    return heap->size;
}

/**
 * Get maximum element (at root)
 * Complexity: O(1)
 */
bool getMax(MinMaxHeap *heap, Post *result) {
    // Validate inputs
    if (heap == NULL || result == NULL) {
        fprintf(stderr, "Error: Invalid parameters to getMax\n");
        return false;
    }
    
    if (isEmpty(heap)) {
        fprintf(stderr, "Error: Cannot get max from empty heap\n");
        return false;
    }
    
    // Maximum is always at root (index 0) in min-max heap
    *result = heap->posts[0];
    return true;
}

/**
 * Get minimum element (one of root's children)
 * Complexity: O(1)
 */
bool getMin(MinMaxHeap *heap, Post *result) {
    // Validate inputs
    if (heap == NULL || result == NULL) {
        fprintf(stderr, "Error: Invalid parameters to getMin\n");
        return false;
    }
    
    if (isEmpty(heap)) {
        fprintf(stderr, "Error: Cannot get min from empty heap\n");
        return false;
    }
    
    // Special case: only one element
    if (heap->size == 1) {
        *result = heap->posts[0];
        return true;
    }
    
    // Special case: two elements (min is at index 1)
    if (heap->size == 2) {
        *result = heap->posts[1];
        return true;
    }
    
    // General case: min is the smaller of the two children of root
    if (heap->posts[1].risk < heap->posts[2].risk) {
        *result = heap->posts[1];
    } else {
        *result = heap->posts[2];
    }
    
    return true;
}

/**
 * Insert a new post into the heap
 * Complexity: O(log K)
 */
bool insert(MinMaxHeap *heap, Post post) {
    // Validate inputs
    if (heap == NULL) {
        fprintf(stderr, "Error: Heap is NULL\n");
        return false;
    }
    
    if (isFull(heap)) {
        fprintf(stderr, "Error: Cannot insert into full heap\n");
        return false;
    }
    
    // Add post at the end
    heap->posts[heap->size] = post;
    
    // Restore heap property by bubbling up
    bubbleUp(heap, heap->size);
    
    // Increment size
    heap->size++;
    
    return true;
}

/**
 * Extract maximum element (root)
 * Complexity: O(log K)
 */
bool extractMax(MinMaxHeap *heap, Post *result) {
    // Validate inputs
    if (heap == NULL || result == NULL) {
        fprintf(stderr, "Error: Invalid parameters to extractMax\n");
        return false;
    }
    
    if (isEmpty(heap)) {
        fprintf(stderr, "Error: Cannot extract from empty heap\n");
        return false;
    }
    
    // Store max element (root)
    *result = heap->posts[0];
    
    // Move last element to root
    heap->size--;
    
    if (heap->size > 0) {
        heap->posts[0] = heap->posts[heap->size];
        
        // Restore heap property by trickling down
        trickleDown(heap, 0);
    }
    
    return true;
}

/**
 * Extract minimum element (one of root's children)
 * Complexity: O(log K)
 */
bool extractMin(MinMaxHeap *heap, Post *result) {
    // Validate inputs
    if (heap == NULL || result == NULL) {
        fprintf(stderr, "Error: Invalid parameters to extractMin\n");
        return false;
    }
    
    if (isEmpty(heap)) {
        fprintf(stderr, "Error: Cannot extract from empty heap\n");
        return false;
    }
    
    int minIdx;
    
    // Special case: only one element
    if (heap->size == 1) {
        *result = heap->posts[0];
        heap->size = 0;
        return true;
    }
    
    // Special case: two elements (min is at index 1)
    if (heap->size == 2) {
        *result = heap->posts[1];
        heap->size = 1;
        return true;
    }
    
    // General case: find min among root's children
    if (heap->posts[1].risk < heap->posts[2].risk) {
        minIdx = 1;
    } else {
        minIdx = 2;
    }
    
    // Store min element
    *result = heap->posts[minIdx];
    
    // Move last element to min position
    heap->size--;
    
    if (minIdx < heap->size) {
        heap->posts[minIdx] = heap->posts[heap->size];
        
        // Restore heap property by trickling down
        trickleDown(heap, minIdx);
    }
    
    return true;
}

/* ============================================================================
 * UTILITY FUNCTIONS IMPLEMENTATION
 * ============================================================================ */

/**
 * Destroy heap and free memory
 * Complexity: O(1)
 */
void destroyHeap(MinMaxHeap **heap) {
    if (heap == NULL || *heap == NULL) {
        return;
    }
    
    if ((*heap)->posts != NULL) {
        free((*heap)->posts);
    }
    
    free(*heap);
    *heap = NULL;
}

/**
 * Print heap contents for debugging
 * Complexity: O(K)
 */
void printHeap(MinMaxHeap *heap) {
    if (heap == NULL) {
        printf("Heap is NULL\n");
        return;
    }
    
    printf("Heap (size=%d, capacity=%d):\n", heap->size, heap->capacity);
    
    if (isEmpty(heap)) {
        printf("  (empty)\n");
        return;
    }
    
    // Print level by level
    int level = 0;
    int levelStart = 0;
    int levelEnd = 1;
    
    while (levelStart < heap->size) {
        printf("  Level %d (%s): ", level, (level % 2 == 0) ? "MAX" : "MIN");
        
        for (int i = levelStart; i < levelEnd && i < heap->size; i++) {
            printf("[%lu:%.2f] ", heap->posts[i].id, heap->posts[i].risk);
        }
        printf("\n");
        
        level++;
        levelStart = levelEnd;
        levelEnd = levelStart + (1 << level);
    }
}

/**
 * Verify min-max heap property
 * Complexity: O(K)
 */
bool verifyHeapProperty(MinMaxHeap *heap) {
    if (heap == NULL || isEmpty(heap)) {
        return true;
    }
    
    for (int i = 0; i < heap->size; i++) {
        int left = leftChild(i);
        int right = rightChild(i);
        
        if (isMaxLevel(i)) {
            // At max level: parent >= children
            if (left < heap->size && heap->posts[i].risk < heap->posts[left].risk) {
                printf("Heap property violated at index %d (max level): parent %.2f < left child %.2f\n",
                       i, heap->posts[i].risk, heap->posts[left].risk);
                return false;
            }
            if (right < heap->size && heap->posts[i].risk < heap->posts[right].risk) {
                printf("Heap property violated at index %d (max level): parent %.2f < right child %.2f\n",
                       i, heap->posts[i].risk, heap->posts[right].risk);
                return false;
            }
        } else {
            // At min level: parent <= children
            if (left < heap->size && heap->posts[i].risk > heap->posts[left].risk) {
                printf("Heap property violated at index %d (min level): parent %.2f > left child %.2f\n",
                       i, heap->posts[i].risk, heap->posts[left].risk);
                return false;
            }
            if (right < heap->size && heap->posts[i].risk > heap->posts[right].risk) {
                printf("Heap property violated at index %d (min level): parent %.2f > right child %.2f\n",
                       i, heap->posts[i].risk, heap->posts[right].risk);
                return false;
            }
        }
    }
    
    return true;
}

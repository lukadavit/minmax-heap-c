#ifndef MAXHEAP_H
#define MAXHEAP_H

#include <stdbool.h>

#define MAX_CAPACITY 1000

/**
 * Structure representing a post with an ID and risk level
 */
typedef struct {
    int id;
    void* risk;  // Generic pointer to handle different risk types
} Post;

/**
 * Structure representing a Max Heap for priority queue operations
 */
typedef struct {
    Post posts[MAX_CAPACITY];
    unsigned int indexMin;  // Index of the post with minimum risk
    unsigned int size;      // Current number of posts in the heap
} MaxHeap;

/**
 * Global counters for performance analysis
 */
extern unsigned long comparison_count;
extern unsigned long swap_count;

/**
 * Reset performance counters
 */
void resetCounters();

/**
 * Creates and initializes an empty MaxHeap
 * @return An initialized empty MaxHeap with size 0
 */
MaxHeap create();

/**
 * Inserts a post into the heap
 * @param heap Pointer to the MaxHeap
 * @param post The post to insert
 * @precondition size < MAX_CAPACITY
 */
void insert(MaxHeap* heap, Post post);

/**
 * Extracts and removes the post with maximum risk
 * @param heap Pointer to the MaxHeap
 * @return The post with maximum risk
 * @precondition size > 0
 */
Post extractMax(MaxHeap* heap);

/**
 * Returns the post with maximum risk without removing it
 * @param heap Pointer to the MaxHeap
 * @return The post with maximum risk
 * @precondition size > 0
 */
Post getMax(MaxHeap* heap);

/**
 * Removes the post with minimum risk
 * @param heap Pointer to the MaxHeap
 * @precondition size > 0
 */
void deleteMin(MaxHeap* heap);

/**
 * Returns the post with minimum risk without removing it
 * @param heap Pointer to the MaxHeap
 * @return The post with minimum risk
 * @precondition size > 0
 */
Post getMin(MaxHeap* heap);

/**
 * Checks if the heap is empty
 * @param heap Pointer to the MaxHeap
 * @return true if size == 0, false otherwise
 */
bool isEmpty(MaxHeap* heap);

/**
 * Checks if the heap is full
 * @param heap Pointer to the MaxHeap
 * @return true if size == MAX_CAPACITY, false otherwise
 */
bool isFull(MaxHeap* heap);

/**
 * Helper function to compare two risks (assumes int* for now)
 * @param risk1 First risk pointer
 * @param risk2 Second risk pointer
 * @return Positive if risk1 > risk2, negative if risk1 < risk2, 0 if equal
 */
int compareRisk(void* risk1, void* risk2);

#endif // MAXHEAP_H
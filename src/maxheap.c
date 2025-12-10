#include "maxheap.h"
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

unsigned long comparison_count = 0;
unsigned long swap_count = 0;

void resetCounters() {
    comparison_count = 0;
    swap_count = 0;
}

/**
 * Helper function to compare two risks (assumes int* for this implementation)
 */
int compareRisk(void* risk1, void* risk2) {
    comparison_count++;  // Count comparisons
    if (risk1 == NULL || risk2 == NULL) return 0;
    return *(int*)risk1 - *(int*)risk2;
}

/**
 * Helper function to swap two posts
 */
static void swap(Post* a, Post* b) {
    swap_count++;  // Count swaps
    Post temp = *a;
    *a = *b;
    *b = temp;
}

/**
 * Helper function to restore heap property upward (after insertion)
 */
static void heapifyUp(MaxHeap* heap, unsigned int index) {
    while (index > 0) {
        unsigned int parent = (index - 1) / 2;
        
        if (compareRisk(heap->posts[index].risk, heap->posts[parent].risk) <= 0) {
            break;
        }
        
        swap(&heap->posts[index], &heap->posts[parent]);
        index = parent;
    }
}

/**
 * Helper function to restore heap property downward (after extraction)
 */
static void heapifyDown(MaxHeap* heap, unsigned int index) {
    while (2 * index + 1 < heap->size) {
        unsigned int left = 2 * index + 1;
        unsigned int right = 2 * index + 2;
        unsigned int largest = index;
        
        if (compareRisk(heap->posts[left].risk, heap->posts[largest].risk) > 0) {
            largest = left;
        }
        
        if (right < heap->size && 
            compareRisk(heap->posts[right].risk, heap->posts[largest].risk) > 0) {
            largest = right;
        }
        
        if (largest == index) {
            break;
        }
        
        swap(&heap->posts[index], &heap->posts[largest]);
        index = largest;
    }
}

/**
 * Helper function to update indexMin
 */
static void updateIndexMin(MaxHeap* heap) {
    if (heap->size == 0) {
        heap->indexMin = 0;
        return;
    }
    
    heap->indexMin = 0;
    for (unsigned int i = 1; i < heap->size; i++) {
        if (compareRisk(heap->posts[i].risk, heap->posts[heap->indexMin].risk) < 0) {
            heap->indexMin = i;
        }
    }
}

MaxHeap create() {
    MaxHeap heap;
    heap.size = 0;
    heap.indexMin = 0;
    return heap;
}

void insert(MaxHeap* heap, Post post) {
    if (heap->size >= MAX_CAPACITY) {
        fprintf(stderr, "Error: Heap is full\n");
        return;
    }
    
    heap->posts[heap->size] = post;
    heapifyUp(heap, heap->size);
    heap->size++;
    
    // Note: indexMin updated lazily in getMin() to maintain O(log K) complexity
}

Post extractMax(MaxHeap* heap) {
    if (heap->size == 0) {
        fprintf(stderr, "Error: Heap is empty\n");
        Post empty = {-1, NULL};
        return empty;
    }
    
    Post maxPost = heap->posts[0];
    
    heap->posts[0] = heap->posts[heap->size - 1];
    heap->size--;
    
    if (heap->size > 0) {
        heapifyDown(heap, 0);
    }
    
    // Note: indexMin updated lazily in getMin() to maintain O(log K) complexity
    return maxPost;
}

Post getMax(MaxHeap* heap) {
    if (heap->size == 0) {
        fprintf(stderr, "Error: Heap is empty\n");
        Post empty = {-1, NULL};
        return empty;
    }
    
    return heap->posts[0];
}

void deleteMin(MaxHeap* heap) {
    if (heap->size == 0) {
        fprintf(stderr, "Error: Heap is empty\n");
        return;
    }
    
    unsigned int minIndex = heap->indexMin;
    
    // Replace min with last element
    heap->posts[minIndex] = heap->posts[heap->size - 1];
    heap->size--;
    
    if (heap->size > 0) {
        // Restore heap property
        // First try heapifyUp in case the new element is larger
        heapifyUp(heap, minIndex);
        // Then try heapifyDown in case it's smaller
        heapifyDown(heap, minIndex);
        
        updateIndexMin(heap);
    }
}

Post getMin(MaxHeap* heap) {
    if (heap->size == 0) {
        fprintf(stderr, "Error: Heap is empty\n");
        Post empty = {-1, NULL};
        return empty;
    }
    
    // Lazy update: only compute when needed
    updateIndexMin(heap);
    return heap->posts[heap->indexMin];
}

bool isEmpty(MaxHeap* heap) {
    return heap->size == 0;
}

bool isFull(MaxHeap* heap) {
    return heap->size == MAX_CAPACITY;
}
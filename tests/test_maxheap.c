#include "maxheap.h"
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

// Helper function to create a post with int risk
Post createPost(int id, int riskValue) {
    Post p;
    p.id = id;
    int* risk = (int*)malloc(sizeof(int));
    *risk = riskValue;
    p.risk = risk;
    return p;
}

// Helper function to verify heap property
bool verifyHeapProperty(MaxHeap* heap) {
    for (unsigned int i = 0; i < heap->size; i++) {
        unsigned int left = 2 * i + 1;
        unsigned int right = 2 * i + 2;
        
        if (left < heap->size) {
            if (compareRisk(heap->posts[i].risk, heap->posts[left].risk) < 0) {
                return false;
            }
        }
        
        if (right < heap->size) {
            if (compareRisk(heap->posts[i].risk, heap->posts[right].risk) < 0) {
                return false;
            }
        }
    }
    return true;
}

// Test 1: create()
void test_create() {
    printf("Test 1: create() ... ");
    MaxHeap heap = create();
    
    assert(heap.size == 0);
    assert(isEmpty(&heap) == true);
    assert(isFull(&heap) == false);
    
    printf("PASSED\n");
}

// Test 2: insert() - Single Element
void test_insert_single() {
    printf("Test 2: insert() - Single Element ... ");
    MaxHeap heap = create();
    
    Post p = createPost(1, 50);
    insert(&heap, p);
    
    assert(heap.size == 1);
    assert(*(int*)getMax(&heap).risk == 50);
    assert(*(int*)getMin(&heap).risk == 50);
    assert(verifyHeapProperty(&heap) == true);
    
    free(p.risk);
    printf("PASSED\n");
}

// Test 3: insert() - Multiple Elements
void test_insert_multiple() {
    printf("Test 3: insert() - Multiple Elements ... ");
    MaxHeap heap = create();
    
    int risks[] = {30, 50, 20, 80, 40};
    Post posts[5];
    
    for (int i = 0; i < 5; i++) {
        posts[i] = createPost(i, risks[i]);
        insert(&heap, posts[i]);
    }
    
    assert(heap.size == 5);
    assert(*(int*)getMax(&heap).risk == 80);
    assert(verifyHeapProperty(&heap) == true);
    
    for (int i = 0; i < 5; i++) {
        free(posts[i].risk);
    }
    printf("PASSED\n");
}

// Test 4: extractMax()
void test_extract_max() {
    printf("Test 4: extractMax() ... ");
    MaxHeap heap = create();
    
    int risks[] = {30, 50, 20, 80, 40};
    Post posts[5];
    
    for (int i = 0; i < 5; i++) {
        posts[i] = createPost(i, risks[i]);
        insert(&heap, posts[i]);
    }
    
    Post maxPost = extractMax(&heap);
    
    assert(*(int*)maxPost.risk == 80);
    assert(heap.size == 4);
    assert(*(int*)getMax(&heap).risk == 50);
    assert(verifyHeapProperty(&heap) == true);
    
    for (int i = 0; i < 5; i++) {
        free(posts[i].risk);
    }
    printf("PASSED\n");
}

// Test 5: getMin() / deleteMin()
void test_min_operations() {
    printf("Test 5: getMin() / deleteMin() ... ");
    MaxHeap heap = create();
    
    int risks[] = {30, 50, 20, 80, 40};
    Post posts[5];
    
    for (int i = 0; i < 5; i++) {
        posts[i] = createPost(i, risks[i]);
        insert(&heap, posts[i]);
    }
    
    assert(*(int*)getMin(&heap).risk == 20);
    
    deleteMin(&heap);
    
    assert(heap.size == 4);
    assert(*(int*)getMin(&heap).risk == 30);
    assert(verifyHeapProperty(&heap) == true);
    
    for (int i = 0; i < 5; i++) {
        free(posts[i].risk);
    }
    printf("PASSED\n");
}

// Test 6: Capacity Management
void test_capacity() {
    printf("Test 6: Capacity Management ... ");
    MaxHeap heap = create();
    
    // Insert until almost full (test with small number for speed)
    for (int i = 0; i < 10; i++) {
        Post p = createPost(i, i * 10);
        insert(&heap, p);
    }
    
    assert(heap.size == 10);
    assert(isEmpty(&heap) == false);
    
    // Clean up
    for (int i = 0; i < 10; i++) {
        Post p = extractMax(&heap);
        free(p.risk);
    }
    
    assert(isEmpty(&heap) == true);
    
    printf("PASSED\n");
}

// Test 7: Edge Cases
void test_edge_cases() {
    printf("Test 7: Edge Cases ... ");
    MaxHeap heap = create();
    
    // Test with identical risks
    Post p1 = createPost(1, 50);
    Post p2 = createPost(2, 50);
    Post p3 = createPost(3, 50);
    
    insert(&heap, p1);
    insert(&heap, p2);
    insert(&heap, p3);
    
    assert(heap.size == 3);
    assert(verifyHeapProperty(&heap) == true);
    
    // Test with risk = 0
    Post p4 = createPost(4, 0);
    insert(&heap, p4);
    assert(*(int*)getMin(&heap).risk == 0);
    
    // Clean up
    free(p1.risk);
    free(p2.risk);
    free(p3.risk);
    free(p4.risk);
    
    printf("PASSED\n");
}

// Test 8: Heap Property Verification
void test_heap_property() {
    printf("Test 8: Heap Property Verification ... ");
    MaxHeap heap = create();
    
    // Insert random values
    int risks[] = {45, 12, 78, 34, 90, 23, 67, 56};
    Post posts[8];
    
    for (int i = 0; i < 8; i++) {
        posts[i] = createPost(i, risks[i]);
        insert(&heap, posts[i]);
        assert(verifyHeapProperty(&heap) == true);
    }
    
    // Extract all and verify property maintained
    while (!isEmpty(&heap)) {
        extractMax(&heap);
        if (!isEmpty(&heap)) {
            assert(verifyHeapProperty(&heap) == true);
        }
    }
    
    for (int i = 0; i < 8; i++) {
        free(posts[i].risk);
    }
    
    printf("PASSED\n");
}

int main() {
    printf("=== Running MaxHeap Unit Tests ===\n\n");
    
    test_create();
    test_insert_single();
    test_insert_multiple();
    test_extract_max();
    test_min_operations();
    test_capacity();
    test_edge_cases();
    test_heap_property();
    
    printf("\n=== All Tests PASSED ===\n");
    
    return 0;
}
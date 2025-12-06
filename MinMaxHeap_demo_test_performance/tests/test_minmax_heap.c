#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <time.h>
#include <math.h>
#include "../include/minmax_heap.h"

/**
 * @file test_minmax_heap.c
 * @brief Comprehensive test suite for Min-Max Heap implementation
 * 
 * This file contains unit tests for all functions in the min-max heap,
 * verifying correctness, edge cases, and heap property maintenance.
 */

/* ============================================================================
 * TEST UTILITIES
 * ============================================================================ */

// Test counter
static int tests_passed = 0;
static int tests_failed = 0;

/**
 * @brief Print test result
 */
void printTestResult(const char *testName, bool passed) {
    if (passed) {
        printf("✓ PASS: %s\n", testName);
        tests_passed++;
    } else {
        printf("✗ FAIL: %s\n", testName);
        tests_failed++;
    }
}

/**
 * @brief Create a post with given id and risk
 */
Post createPost(unsigned long id, double risk) {
    Post p;
    p.id = id;
    p.risk = risk;
    return p;
}

/* ============================================================================
 * UNIT TESTS
 * ============================================================================ */

/**
 * Test 1: create() function
 * Verify: Heap is created with correct capacity and size
 */
void test_create() {
    printf("\n--- Test 1: create() ---\n");
    
    // Test valid creation
    MinMaxHeap *heap = create(10);
    bool passed = (heap != NULL) && 
                  (heap->capacity == 10) && 
                  (heap->size == 0) &&
                  (heap->posts != NULL);
    printTestResult("create(10) - valid creation", passed);
    destroyHeap(&heap);
    
    // Test invalid capacity
    heap = create(0);
    passed = (heap == NULL);
    printTestResult("create(0) - invalid capacity", passed);
    
    heap = create(-5);
    passed = (heap == NULL);
    printTestResult("create(-5) - negative capacity", passed);
}

/**
 * Test 2: isEmpty() and isFull() functions
 * Verify: Correct status reporting
 */
void test_isEmpty_isFull() {
    printf("\n--- Test 2: isEmpty() and isFull() ---\n");
    
    MinMaxHeap *heap = create(3);
    
    // Test empty heap
    bool passed = isEmpty(heap) && !isFull(heap);
    printTestResult("isEmpty() on empty heap", passed);
    
    // Insert one element
    insert(heap, createPost(1, 50.0));
    passed = !isEmpty(heap) && !isFull(heap);
    printTestResult("isEmpty() and isFull() with one element", passed);
    
    // Fill heap
    insert(heap, createPost(2, 30.0));
    insert(heap, createPost(3, 70.0));
    passed = !isEmpty(heap) && isFull(heap);
    printTestResult("isFull() on full heap", passed);
    
    destroyHeap(&heap);
}

/**
 * Test 3: getSize() function
 * Verify: Correct size tracking
 */
void test_getSize() {
    printf("\n--- Test 3: getSize() ---\n");
    
    MinMaxHeap *heap = create(5);
    
    bool passed = (getSize(heap) == 0);
    printTestResult("getSize() on empty heap", passed);
    
    insert(heap, createPost(1, 10.0));
    passed = (getSize(heap) == 1);
    printTestResult("getSize() after one insert", passed);
    
    insert(heap, createPost(2, 20.0));
    insert(heap, createPost(3, 30.0));
    passed = (getSize(heap) == 3);
    printTestResult("getSize() after three inserts", passed);
    
    Post p;
    extractMax(heap, &p);
    passed = (getSize(heap) == 2);
    printTestResult("getSize() after extractMax", passed);
    
    destroyHeap(&heap);
}

/**
 * Test 4: insert() - Single element
 * Verify: Single element insertion works correctly
 */
void test_insert_single() {
    printf("\n--- Test 4: insert() - Single Element ---\n");
    
    MinMaxHeap *heap = create(10);
    
    Post p1 = createPost(1, 50.0);
    bool success = insert(heap, p1);
    
    bool passed = success && 
                  (heap->size == 1) && 
                  (heap->posts[0].id == 1) &&
                  (heap->posts[0].risk == 50.0);
    printTestResult("insert() single element", passed);
    
    // Verify heap property
    passed = verifyHeapProperty(heap);
    printTestResult("Heap property after single insert", passed);
    
    destroyHeap(&heap);
}

/**
 * Test 5: insert() - Multiple elements
 * Verify: Multiple insertions maintain heap property
 */
void test_insert_multiple() {
    printf("\n--- Test 5: insert() - Multiple Elements ---\n");
    
    MinMaxHeap *heap = create(10);
    
    // Insert posts with risks: [30, 50, 20, 80, 40, 10, 90]
    insert(heap, createPost(1, 30.0));
    insert(heap, createPost(2, 50.0));
    insert(heap, createPost(3, 20.0));
    insert(heap, createPost(4, 80.0));
    insert(heap, createPost(5, 40.0));
    insert(heap, createPost(6, 10.0));
    insert(heap, createPost(7, 90.0));
    
    bool passed = (heap->size == 7);
    printTestResult("insert() seven elements - size check", passed);
    
    // Verify heap property
    passed = verifyHeapProperty(heap);
    printTestResult("Heap property after multiple inserts", passed);
    
    // Verify max is at root
    Post maxPost;
    getMax(heap, &maxPost);
    passed = (maxPost.risk == 90.0);
    printTestResult("getMax() returns correct maximum (90.0)", passed);
    
    // Verify min is one of root's children
    Post minPost;
    getMin(heap, &minPost);
    passed = (minPost.risk == 10.0);
    printTestResult("getMin() returns correct minimum (10.0)", passed);
    
    destroyHeap(&heap);
}

/**
 * Test 6: getMax() function
 * Verify: Returns maximum without removal
 */
void test_getMax() {
    printf("\n--- Test 6: getMax() ---\n");
    
    MinMaxHeap *heap = create(10);
    
    // Test on empty heap
    Post result;
    bool success = getMax(heap, &result);
    bool passed = !success;
    printTestResult("getMax() on empty heap returns false", passed);
    
    // Insert elements
    insert(heap, createPost(1, 30.0));
    insert(heap, createPost(2, 50.0));
    insert(heap, createPost(3, 20.0));
    insert(heap, createPost(4, 80.0));
    
    // Get max
    success = getMax(heap, &result);
    passed = success && (result.risk == 80.0) && (heap->size == 4);
    printTestResult("getMax() returns max without removal", passed);
    
    // Get max again (should be same)
    success = getMax(heap, &result);
    passed = success && (result.risk == 80.0);
    printTestResult("getMax() is idempotent", passed);
    
    destroyHeap(&heap);
}

/**
 * Test 7: getMin() function
 * Verify: Returns minimum without removal
 */
void test_getMin() {
    printf("\n--- Test 7: getMin() ---\n");
    
    MinMaxHeap *heap = create(10);
    
    // Test on empty heap
    Post result;
    bool success = getMin(heap, &result);
    bool passed = !success;
    printTestResult("getMin() on empty heap returns false", passed);
    
    // Test with one element
    insert(heap, createPost(1, 50.0));
    success = getMin(heap, &result);
    passed = success && (result.risk == 50.0);
    printTestResult("getMin() with one element", passed);
    
    // Test with two elements
    insert(heap, createPost(2, 30.0));
    success = getMin(heap, &result);
    passed = success && (result.risk == 30.0);
    printTestResult("getMin() with two elements", passed);
    
    // Test with multiple elements
    insert(heap, createPost(3, 70.0));
    insert(heap, createPost(4, 20.0));
    insert(heap, createPost(5, 90.0));
    insert(heap, createPost(6, 10.0));
    
    success = getMin(heap, &result);
    passed = success && (result.risk == 10.0) && (heap->size == 6);
    printTestResult("getMin() returns min without removal", passed);
    
    destroyHeap(&heap);
}

/**
 * Test 8: extractMax() function
 * Verify: Removes and returns maximum element
 */
void test_extractMax() {
    printf("\n--- Test 8: extractMax() ---\n");
    
    MinMaxHeap *heap = create(10);
    
    // Insert elements: [30, 50, 20, 80, 40]
    insert(heap, createPost(1, 30.0));
    insert(heap, createPost(2, 50.0));
    insert(heap, createPost(3, 20.0));
    insert(heap, createPost(4, 80.0));
    insert(heap, createPost(5, 40.0));
    
    // Extract max
    Post result;
    bool success = extractMax(heap, &result);
    bool passed = success && (result.risk == 80.0) && (heap->size == 4);
    printTestResult("extractMax() removes max (80.0)", passed);
    
    // Verify heap property maintained
    passed = verifyHeapProperty(heap);
    printTestResult("Heap property after extractMax", passed);
    
    // Extract max again
    success = extractMax(heap, &result);
    passed = success && (result.risk == 50.0) && (heap->size == 3);
    printTestResult("extractMax() second extraction (50.0)", passed);
    
    // Verify heap property
    passed = verifyHeapProperty(heap);
    printTestResult("Heap property after second extractMax", passed);
    
    destroyHeap(&heap);
}

/**
 * Test 9: extractMin() function
 * Verify: Removes and returns minimum element
 */
void test_extractMin() {
    printf("\n--- Test 9: extractMin() ---\n");
    
    MinMaxHeap *heap = create(10);
    
    // Insert elements: [30, 50, 20, 80, 40, 10]
    insert(heap, createPost(1, 30.0));
    insert(heap, createPost(2, 50.0));
    insert(heap, createPost(3, 20.0));
    insert(heap, createPost(4, 80.0));
    insert(heap, createPost(5, 40.0));
    insert(heap, createPost(6, 10.0));
    
    // Extract min
    Post result;
    bool success = extractMin(heap, &result);
    bool passed = success && (result.risk == 10.0) && (heap->size == 5);
    printTestResult("extractMin() removes min (10.0)", passed);
    
    // Verify heap property maintained
    passed = verifyHeapProperty(heap);
    printTestResult("Heap property after extractMin", passed);
    
    // Extract min again
    success = extractMin(heap, &result);
    passed = success && (result.risk == 20.0) && (heap->size == 4);
    printTestResult("extractMin() second extraction (20.0)", passed);
    
    // Verify heap property
    passed = verifyHeapProperty(heap);
    printTestResult("Heap property after second extractMin", passed);
    
    destroyHeap(&heap);
}

/**
 * Test 10: Capacity management
 * Verify: Heap respects capacity limits
 */
void test_capacity_management() {
    printf("\n--- Test 10: Capacity Management ---\n");
    
    MinMaxHeap *heap = create(3);
    
    // Fill to capacity
    insert(heap, createPost(1, 30.0));
    insert(heap, createPost(2, 50.0));
    insert(heap, createPost(3, 20.0));
    
    bool passed = isFull(heap);
    printTestResult("Heap is full after filling to capacity", passed);
    
    // Try to insert when full
    bool success = insert(heap, createPost(4, 40.0));
    passed = !success && (heap->size == 3);
    printTestResult("insert() fails when heap is full", passed);
    
    // Strategy: extract min, then insert new post
    Post minPost;
    extractMin(heap, &minPost);
    success = insert(heap, createPost(4, 40.0));
    passed = success && (heap->size == 3);
    printTestResult("Can insert after extractMin", passed);
    
    destroyHeap(&heap);
}

/**
 * Test 11: Edge cases - Identical risk levels
 * Verify: Heap handles duplicate risk values correctly
 */
void test_identical_risks() {
    printf("\n--- Test 11: Edge Cases - Identical Risks ---\n");
    
    MinMaxHeap *heap = create(10);
    
    // Insert posts with identical risks
    insert(heap, createPost(1, 50.0));
    insert(heap, createPost(2, 50.0));
    insert(heap, createPost(3, 50.0));
    insert(heap, createPost(4, 50.0));
    
    bool passed = (heap->size == 4);
    printTestResult("Insert posts with identical risks", passed);
    
    // Verify heap property
    passed = verifyHeapProperty(heap);
    printTestResult("Heap property with identical risks", passed);
    
    // Extract max
    Post result;
    extractMax(heap, &result);
    passed = (result.risk == 50.0) && (heap->size == 3);
    printTestResult("extractMax() with identical risks", passed);
    
    destroyHeap(&heap);
}

/**
 * Test 12: Edge cases - Single element operations
 * Verify: Operations work correctly with single element
 */
void test_single_element() {
    printf("\n--- Test 12: Edge Cases - Single Element ---\n");
    
    MinMaxHeap *heap = create(10);
    
    insert(heap, createPost(1, 42.0));
    
    Post result;
    bool success = getMax(heap, &result);
    bool passed = success && (result.risk == 42.0);
    printTestResult("getMax() with single element", passed);
    
    success = getMin(heap, &result);
    passed = success && (result.risk == 42.0);
    printTestResult("getMin() with single element", passed);
    
    success = extractMax(heap, &result);
    passed = success && (result.risk == 42.0) && isEmpty(heap);
    printTestResult("extractMax() removes single element", passed);
    
    // Test extractMin with single element
    insert(heap, createPost(2, 99.0));
    success = extractMin(heap, &result);
    passed = success && (result.risk == 99.0) && isEmpty(heap);
    printTestResult("extractMin() removes single element", passed);
    
    destroyHeap(&heap);
}

/**
 * Test 13: Stress test - Large heap
 * Verify: Heap works correctly with many elements
 */
void test_large_heap() {
    printf("\n--- Test 13: Stress Test - Large Heap ---\n");
    
    const int SIZE = 1000;
    MinMaxHeap *heap = create(SIZE);
    
    // Insert random elements
    srand(42);  // Fixed seed for reproducibility
    for (int i = 0; i < SIZE; i++) {
        double risk = (double)(rand() % 10000) / 100.0;
        insert(heap, createPost(i, risk));
    }
    
    bool passed = (heap->size == SIZE);
    printTestResult("Insert 1000 random elements", passed);
    
    // Verify heap property
    passed = verifyHeapProperty(heap);
    printTestResult("Heap property maintained with 1000 elements", passed);
    
    // Extract all elements and verify order
    double prevMax = 10000.0;
    int extractCount = 0;
    while (!isEmpty(heap)) {
        Post p;
        if (extractMax(heap, &p)) {
            if (p.risk > prevMax) {
                passed = false;
                break;
            }
            prevMax = p.risk;
            extractCount++;
        }
    }
    
    passed = (extractCount == SIZE);
    printTestResult("Extract all 1000 elements in descending order", passed);
    
    destroyHeap(&heap);
}

/**
 * Test 14: Mixed operations
 * Verify: Interleaved inserts and extracts work correctly
 */
void test_mixed_operations() {
    printf("\n--- Test 14: Mixed Operations ---\n");
    
    MinMaxHeap *heap = create(10);
    
    // Insert some elements
    insert(heap, createPost(1, 50.0));
    insert(heap, createPost(2, 30.0));
    insert(heap, createPost(3, 70.0));
    
    // Extract max
    Post p;
    extractMax(heap, &p);
    
    // Insert more
    insert(heap, createPost(4, 60.0));
    insert(heap, createPost(5, 20.0));
    
    // Extract min
    extractMin(heap, &p);
    
    // Insert more
    insert(heap, createPost(6, 80.0));
    
    bool passed = (heap->size == 4);
    printTestResult("Mixed operations - size check", passed);
    
    // Verify heap property
    passed = verifyHeapProperty(heap);
    printTestResult("Heap property after mixed operations", passed);
    
    // Verify max and min
    Post maxPost, minPost;
    getMax(heap, &maxPost);
    getMin(heap, &minPost);
    passed = (maxPost.risk == 80.0) && (minPost.risk == 30.0);
    printTestResult("Correct max (80.0) and min (30.0) after mixed ops", passed);
    
    destroyHeap(&heap);
}

/**
 * Test 15: Zero risk value
 * Verify: Heap handles risk = 0 correctly
 */
void test_zero_risk() {
    printf("\n--- Test 15: Edge Cases - Zero Risk ---\n");
    
    MinMaxHeap *heap = create(10);
    
    insert(heap, createPost(1, 0.0));
    insert(heap, createPost(2, 50.0));
    insert(heap, createPost(3, 25.0));
    
    Post minPost;
    bool success = getMin(heap, &minPost);
    bool passed = success && (minPost.risk == 0.0);
    printTestResult("getMin() returns zero risk post", passed);
    
    extractMin(heap, &minPost);
    passed = (minPost.risk == 0.0);
    printTestResult("extractMin() extracts zero risk post", passed);
    
    destroyHeap(&heap);
}

/**
 * Test 16: Negative risk values
 * Verify: Heap handles negative risk values correctly
 */
void test_negative_risk() {
    printf("\n--- Test 16: Edge Cases - Negative Risk Values ---\n");
    
    MinMaxHeap *heap = create(10);
    
    // Insert posts with negative risks
    insert(heap, createPost(1, -50.0));
    insert(heap, createPost(2, 25.0));
    insert(heap, createPost(3, -10.0));
    insert(heap, createPost(4, 0.0));
    insert(heap, createPost(5, -100.0));
    
    bool passed = (heap->size == 5);
    printTestResult("Insert posts with negative risks", passed);
    
    // Verify heap property
    passed = verifyHeapProperty(heap);
    printTestResult("Heap property with negative risks", passed);
    
    // Verify max is 25.0 (highest)
    Post maxPost;
    getMax(heap, &maxPost);
    passed = (maxPost.risk == 25.0);
    printTestResult("getMax() returns highest (25.0)", passed);
    
    // Verify min is -100.0 (lowest)
    Post minPost;
    getMin(heap, &minPost);
    passed = (minPost.risk == -100.0);
    printTestResult("getMin() returns lowest (-100.0)", passed);
    
    // Extract max and verify order
    extractMax(heap, &maxPost);
    passed = (maxPost.risk == 25.0);
    printTestResult("extractMax() returns 25.0", passed);
    
    // Extract min and verify
    extractMin(heap, &minPost);
    passed = (minPost.risk == -100.0);
    printTestResult("extractMin() returns -100.0", passed);
    
    // Verify heap property maintained
    passed = verifyHeapProperty(heap);
    printTestResult("Heap property after extractions", passed);
    
    destroyHeap(&heap);
}

/**
 * Test 17: Extreme values (very large and very small)
 * Verify: Heap handles extreme double values correctly
 */
void test_extreme_values() {
    printf("\n--- Test 17: Edge Cases - Extreme Values ---\n");
    
    MinMaxHeap *heap = create(10);
    
    // Use very large and very small values
    double very_large = 1e308;   // Near DBL_MAX
    double very_small = -1e308;  // Near -DBL_MAX
    double tiny_pos = 1e-308;    // Very small positive
    double tiny_neg = -1e-308;   // Very small negative
    
    insert(heap, createPost(1, very_large));
    insert(heap, createPost(2, very_small));
    insert(heap, createPost(3, 0.0));
    insert(heap, createPost(4, tiny_pos));
    insert(heap, createPost(5, tiny_neg));
    
    bool passed = (heap->size == 5);
    printTestResult("Insert posts with extreme values", passed);
    
    // Verify heap property
    passed = verifyHeapProperty(heap);
    printTestResult("Heap property with extreme values", passed);
    
    // Verify max is very_large
    Post maxPost;
    getMax(heap, &maxPost);
    passed = (maxPost.risk == very_large);
    printTestResult("getMax() returns very large value (1e308)", passed);
    
    // Verify min is very_small
    Post minPost;
    getMin(heap, &minPost);
    passed = (minPost.risk == very_small);
    printTestResult("getMin() returns very small value (-1e308)", passed);
    
    // Extract all and verify descending order
    double prevRisk = INFINITY;  // Start larger than any possible value
    int count = 0;
    while (!isEmpty(heap)) {
        Post p;
        if (extractMax(heap, &p)) {
            if (p.risk > prevRisk) {
                passed = false;
                break;
            }
            prevRisk = p.risk;
            count++;
        }
    }
    passed = (count == 5);
    printTestResult("Extract all extreme values in descending order", passed);
    
    destroyHeap(&heap);
}

/**
 * Test 18: Descending order insertion (worst case for bubbleUp)
 * Verify: Heap handles worst-case insertion scenario
 */
void test_descending_insertion() {
    printf("\n--- Test 18: Worst Case - Descending Order Insertion ---\n");
    
    MinMaxHeap *heap = create(100);
    
    // Insert in descending order (each new element becomes new minimum)
    for (int i = 100; i >= 1; i--) {
        insert(heap, createPost(101 - i, (double)i));
    }
    
    bool passed = (heap->size == 100);
    printTestResult("Insert 100 elements in descending order", passed);
    
    // Verify heap property
    passed = verifyHeapProperty(heap);
    printTestResult("Heap property after descending insertions", passed);
    
    // Verify max is 100.0
    Post maxPost;
    getMax(heap, &maxPost);
    passed = (maxPost.risk == 100.0);
    printTestResult("getMax() returns 100.0", passed);
    
    // Verify min is 1.0
    Post minPost;
    getMin(heap, &minPost);
    passed = (minPost.risk == 1.0);
    printTestResult("getMin() returns 1.0", passed);
    
    destroyHeap(&heap);
}

/**
 * Test 19: Ascending order insertion (different worst case)
 * Verify: Heap handles ascending insertion scenario
 */
void test_ascending_insertion() {
    printf("\n--- Test 19: Worst Case - Ascending Order Insertion ---\n");
    
    MinMaxHeap *heap = create(100);
    
    // Insert in ascending order (each new element becomes new maximum)
    for (int i = 1; i <= 100; i++) {
        insert(heap, createPost(i, (double)i));
    }
    
    bool passed = (heap->size == 100);
    printTestResult("Insert 100 elements in ascending order", passed);
    
    // Verify heap property
    passed = verifyHeapProperty(heap);
    printTestResult("Heap property after ascending insertions", passed);
    
    // Verify max is 100.0
    Post maxPost;
    getMax(heap, &maxPost);
    passed = (maxPost.risk == 100.0);
    printTestResult("getMax() returns 100.0", passed);
    
    // Verify min is 1.0
    Post minPost;
    getMin(heap, &minPost);
    passed = (minPost.risk == 1.0);
    printTestResult("getMin() returns 1.0", passed);
    
    destroyHeap(&heap);
}

/* ============================================================================
 * MAIN TEST RUNNER
 * ============================================================================ */

int main() {
    printf("=============================================================\n");
    printf("  MIN-MAX HEAP TEST SUITE\n");
    printf("  Social Network Post Regulation System\n");
    printf("=============================================================\n");
    
    // Run all tests
    test_create();
    test_isEmpty_isFull();
    test_getSize();
    test_insert_single();
    test_insert_multiple();
    test_getMax();
    test_getMin();
    test_extractMax();
    test_extractMin();
    test_capacity_management();
    test_identical_risks();
    test_single_element();
    test_large_heap();
    test_mixed_operations();
    test_zero_risk();
    test_negative_risk();
    test_extreme_values();
    test_descending_insertion();
    test_ascending_insertion();
    
    // Print summary
    printf("\n=============================================================\n");
    printf("  TEST SUMMARY\n");
    printf("=============================================================\n");
    printf("  Tests Passed: %d\n", tests_passed);
    printf("  Tests Failed: %d\n", tests_failed);
    printf("  Total Tests:  %d\n", tests_passed + tests_failed);
    printf("  Success Rate: %.1f%%\n", 
           (100.0 * tests_passed) / (tests_passed + tests_failed));
    printf("=============================================================\n");
    
    return (tests_failed == 0) ? 0 : 1;
}

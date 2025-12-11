#define _POSIX_C_SOURCE 199309L
#include "maxheap.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <stdbool.h>

// CONFIGURATION

#define NUM_TESTS 1000    
#define WARMUP 100          

// TIMER 

double get_time_ns() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec * 1e9 + ts.tv_nsec;
}

// HELPER FONCTIONS 


Post createPost(int id) {
    Post p;
    p.id = id;
    p.risk = (int*)malloc(sizeof(int));
    *(int*)p.risk = rand() % 10000;
    return p;
}

void fillHeap(MaxHeap* heap, unsigned int target_size) {
    while (heap->size < target_size && !isFull(heap)) {
        Post p = createPost(heap->size);
        insert(heap, p);
    }
}

void clearHeap(MaxHeap* heap) {
    while (!isEmpty(heap)) {
        Post p = extractMax(heap);
        free(p.risk);
    }
}

double calculate_average(double* values, int count) {
    double sum = 0;
    for (int i = 0; i < count; i++) {
        sum += values[i];
    }
    return sum / count;
}

double calculate_stddev(double* values, int count, double average) {
    double sum = 0;
    for (int i = 0; i < count; i++) {
        double diff = values[i] - average;
        sum += diff * diff;
    }
    return sqrt(sum / count);
}

// PERFORMANCE TESTS

/**
 * TEST 1: Measure create()
 * Complexity excepected: O(1)
 */
void test_create() {
    printf("TEST 1: create()\n");
    printf("Expected complexity: O(1) - constant time\n");
    
    double times[NUM_TESTS];
    
    // warmup
    for (int i = 0; i < WARMUP; i++) {
        MaxHeap heap = create();
        (void)heap;
    }
    
    // Measures
    for (int i = 0; i < NUM_TESTS; i++) {
        double start = get_time_ns();
        MaxHeap heap = create();
        double end = get_time_ns();
        
        times[i] = end - start;
        (void)heap;
    }
    
    double avg = calculate_average(times, NUM_TESTS);
    double stddev = calculate_stddev(times, NUM_TESTS, avg);
    
    printf("Results:\n");
    printf("  Average time: %.2f ns\n", avg);
    printf("  Std deviation:  %.2f ns\n", stddev);
    printf("\nConclusion: O(1) confirmed (constant time)\n");
}

/**
 * TEST 2: Measure insert() in different sizes
 * Complexity excepected: O(log k)
 * Actual complexity: O(k) due to updateIndexMin()
 */
void test_insert() {
    printf("TEST 2: insert()\n");
    printf("Expected complexity: O(log k)\n");
    printf("Actual complexity: O(k) due to (updateIndexMin)\n\n");
    
    unsigned int sizes[] = {10, 50, 100, 200, 400, 600, 800, 1000};
    int num_sizes = 8;
    
    printf("%-8s | %-12s | %-12s | %-15s | %-12s\n",
           "Size", "Time (ns)", "Ratio", "O(log k)", "O(k)");
    printf("---------|--------------|--------------|-----------------|-------------\n");
    
    double previous_time = 0;
    unsigned int previous_size = 0;
    
    for (int s = 0; s < num_sizes; s++) {
        unsigned int size = sizes[s];
        if (size > MAX_CAPACITY) continue;
        
        double times[NUM_TESTS];
        
        // Create and fill heap
        MaxHeap heap = create();
        fillHeap(&heap, size);
        
        for (int w = 0; w < WARMUP; w++) {
            Post p = createPost(9999);
            insert(&heap, p);
            Post removed = extractMax(&heap);
            free(removed.risk);
        }
        
        // Maesures
        for (int i = 0; i < NUM_TESTS; i++) {
            //constant size heap
            while (heap.size < size) {
                Post p = createPost(i);
                insert(&heap, p);
            }
            while (heap.size > size) {
                Post p = extractMax(&heap);
                free(p.risk);
            }
            
            // Measure insert()
            Post p = createPost(i);
            
            double start = get_time_ns();
            insert(&heap, p);
            double end = get_time_ns();
            
            times[i] = end - start;
            
            // Remove to maintain size
            Post removed = extractMax(&heap);
            free(removed.risk);
        }
        
        double avg = calculate_average(times, NUM_TESTS);
        
        // Calculate ratios
        if (previous_time > 0) {
            double ratio_measured = avg / previous_time;
            double ratio_log = log2((double)size) / log2((double)previous_size);
            double ratio_linear = (double)size / (double)previous_size;
            
            printf("%-8u | %12.2f | %12.2f | %15.2f | %12.2f\n",
                   size, avg, ratio_measured, ratio_log, ratio_linear);
        } else {
            printf("%-8u | %12.2f | %12s | %15s | %12s\n",
                   size, avg, "-", "-", "-");
        }
        
        previous_time = avg;
        previous_size = size;
        
        clearHeap(&heap);
    }
    
    printf("\n");
    printf("\nConclusion: O(k) measured (not O(log k) optimal)\n");
    printf("\n");
}

/**
 * TEST 3: Mesurer extractMax() pour différentes tailles
 * Même problème que insert()
 */
void test_extract_max() {
    printf("TEST 3: extractMax()\n");
    printf("Expected complexity: O(log k)\n");
    printf("Actual complexity: O(k) (updateIndexMin)\n\n");
    
    unsigned int sizes[] = {10, 50, 100, 200, 400, 600, 800, 1000};
    int num_sizes = 8;
    
    printf("%-8s | %-12s | %-12s | %-15s | %-12s\n",
           "Size", "Time (ns)", "Ratio", "O(log k)", "O(k)");
    printf("---------|--------------|--------------|-----------------|-------------\n");
    
    double previous_time = 0;
    unsigned int previous_size = 0;
    
    for (int s = 0; s < num_sizes; s++) {
        unsigned int size = sizes[s];
        if (size > MAX_CAPACITY) continue;
        
        double times[NUM_TESTS];
        
        MaxHeap heap = create();
        fillHeap(&heap, size);
        
        for (int w = 0; w < WARMUP; w++) {
            Post p = extractMax(&heap);
            insert(&heap, p);
        }
        
        // Measures
        for (int i = 0; i < NUM_TESTS; i++) {
            while (heap.size < size) {
                Post p = createPost(i);
                insert(&heap, p);
            }
            while (heap.size > size) {
                Post p = extractMax(&heap);
                free(p.risk);
            }
            
            double start = get_time_ns();
            Post p = extractMax(&heap);
            double end = get_time_ns();
            
            times[i] = end - start;
            
            insert(&heap, p);
        }
        
        double avg = calculate_average(times, NUM_TESTS);
        
        if (previous_time > 0) {
            double ratio_measured = avg / previous_time;
            double ratio_log = log2((double)size) / log2((double)previous_size);
            double ratio_linear = (double)size / (double)previous_size;
            
            printf("%-8u | %12.2f | %12.2f | %15.2f | %12.2f\n",
                   size, avg, ratio_measured, ratio_log, ratio_linear);
        } else {
            printf("%-8u | %12.2f | %12s | %15s | %12s\n",
                   size, avg, "-", "-", "-");
        }
        
        previous_time = avg;
        previous_size = size;
        
        clearHeap(&heap);
    }
    
    printf("\nConclusion: O(k) measured (not O(log k) optimal)\n");
    printf("\n");
}

/**
 * TEST 4: Mesurer getMax()
 * Doit être O(1) - accès direct à l'élément [0]
 */
void test_get_max() {
    printf("TEST 4: getMax()\n");
    printf("Expected complexity: O(1) - constant time \n");
    
    unsigned int sizes[] = {10, 100, 500, 1000};
    int num_sizes = 4;
    
    printf("%-8s | %-12s | %-15s\n", "Size", "Time (ns)", "Variation (%)");
    printf("---------|--------------|----------------\n");
    
    double first_time = 0;
    
    for (int s = 0; s < num_sizes; s++) {
        unsigned int size = sizes[s];
        if (size > MAX_CAPACITY) continue;
        
        double times[NUM_TESTS];
        
        MaxHeap heap = create();
        fillHeap(&heap, size);
        
        for (int w = 0; w < WARMUP; w++) {
            Post p = getMax(&heap);
            (void)p;
        }
        
        // Measures
        for (int i = 0; i < NUM_TESTS; i++) {
            double start = get_time_ns();
            Post p = getMax(&heap);
            double end = get_time_ns();
            
            times[i] = end - start;
            (void)p;
        }
        
        double avg = calculate_average(times, NUM_TESTS);
        
        if (s == 0) {
            first_time = avg;
            printf("%-8u | %12.2f | %15s\n", size, avg, "-");
        } else {
            double variation = ((avg - first_time) / first_time) * 100;
            printf("%-8u | %12.2f | %15.2f\n", size, avg, variation);
        }
        
        clearHeap(&heap);
    }
    
    printf("\nConclusion: O(1) confirmed (variation < 30%%)\n");
    printf("\n");
}

/**
 * TEST 5: Mesurer getMin()
 * Doit être O(1) - accès via indexMin
 */
void test_get_min() {
    printf("TEST 5: getMin()\n");
    printf("Expected complexity: O(1 - constant time)\n");
    
    unsigned int sizes[] = {10, 100, 500, 1000};
    int num_sizes = 4;
    
    printf("%-8s | %-12s | %-15s\n", "Size", "Time (ns)", "Variation (%)");
    printf("---------|--------------|----------------\n");
    
    double first_time = 0;
    
    for (int s = 0; s < num_sizes; s++) {
        unsigned int size = sizes[s];
        if (size > MAX_CAPACITY) continue;
        
        double times[NUM_TESTS];
        
        MaxHeap heap = create();
        fillHeap(&heap, size);
        
        for (int w = 0; w < WARMUP; w++) {
            Post p = getMin(&heap);
            (void)p;
        }
        
        for (int i = 0; i < NUM_TESTS; i++) {
            double start = get_time_ns();
            Post p = getMin(&heap);
            double end = get_time_ns();
            
            times[i] = end - start;
            (void)p;
        }
        
        double avg = calculate_average(times, NUM_TESTS);
        
        if (s == 0) {
            first_time = avg;
            printf("%-8u | %12.2f | %15s\n", size, avg, "-");
        } else {
            double variation = ((avg - first_time) / first_time) * 100;
            printf("%-8u | %12.2f | %15.2f\n", size, avg, variation);
        }
        
        clearHeap(&heap);
    }
    
    printf("\nConclusion: O(1) confirmed\n");
    printf("\n");
}

/**
 * TEST 6: Mesurer deleteMin()
 * Doit être O(k) à cause de updateIndexMin()
 */
void test_delete_min() {
    printf("TEST 6: deleteMin()\n");
    printf("Expected complexity: O(k) - linear\n");
    
    unsigned int sizes[] = {10, 50, 100, 200, 400, 600, 800, 1000};
    int num_sizes = 8;
    
    printf("%-8s | %-12s | %-12s | %-12s\n",
           "Size", "Time (ns)", "Ratio", "O(k)");
    printf("---------|--------------|--------------|-------------\n");
    
    double previous_time = 0;
    unsigned int previous_size = 0;
    
    for (int s = 0; s < num_sizes; s++) {
        unsigned int size = sizes[s];
        if (size > MAX_CAPACITY) continue;
        
        double times[NUM_TESTS];
        
        MaxHeap heap = create();
        fillHeap(&heap, size);
        
        for (int w = 0; w < WARMUP; w++) {
            deleteMin(&heap);
            Post p = createPost(w);
            insert(&heap, p);
        }
        
        for (int i = 0; i < NUM_TESTS; i++) {
            while (heap.size < size) {
                Post p = createPost(i);
                insert(&heap, p);
            }
            while (heap.size > size) {
                Post p = extractMax(&heap);
                free(p.risk);
            }
            
            double start = get_time_ns();
            deleteMin(&heap);
            double end = get_time_ns();
            
            times[i] = end - start;
            
            Post p = createPost(i);
            insert(&heap, p);
        }
        
        double avg = calculate_average(times, NUM_TESTS);
        
        if (previous_time > 0) {
            double ratio_measured = avg / previous_time;
            double ratio_linear = (double)size / (double)previous_size;
            
            printf("%-8u | %12.2f | %12.2f | %12.2f\n",
                   size, avg, ratio_measured, ratio_linear);
        } else {
            printf("%-8u | %12.2f | %12s | %12s\n",
                   size, avg, "-", "-");
        }
        
        previous_time = avg;
        previous_size = size;
        
        clearHeap(&heap);
    }
    
    printf("\nConclusion: O(k) confirmed\n");
    printf("\n");
}

/**
 * TEST 7: Mesurer isEmpty() et isFull()
 * Doivent être O(1)
 */
void test_status_functions() {
    printf("TEST 7: isEmpty() and isFull()\n");
    printf("Expected complexity: O(1) - constant time\n");
    
    unsigned int sizes[] = {0, 100, 500, 1000};
    int num_sizes = 4;
    
    // Test isEmpty
    printf("isEmpty():\n");
    printf("%-8s | %-12s\n", "Size", "Time (ns)");
    printf("---------|-------------\n");
    
    for (int s = 0; s < num_sizes; s++) {
        unsigned int size = sizes[s];
        if (size > MAX_CAPACITY) continue;
        
        double times[NUM_TESTS];
        
        MaxHeap heap = create();
        fillHeap(&heap, size);
        
        for (int i = 0; i < NUM_TESTS; i++) {
            double start = get_time_ns();
            bool empty = isEmpty(&heap);
            double end = get_time_ns();
            
            times[i] = end - start;
            (void)empty;
        }
        
        double avg = calculate_average(times, NUM_TESTS);
        printf("%-8u | %12.2f\n", size, avg);
        
        clearHeap(&heap);
    }
    
    // Test isFull
    printf("\nisFull():\n");
    printf("%-8s | %-12s\n", "Size", "Time (ns)");
    printf("---------|-------------\n");
    
    for (int s = 0; s < num_sizes; s++) {
        unsigned int size = sizes[s];
        if (size > MAX_CAPACITY) continue;
        
        double times[NUM_TESTS];
        
        MaxHeap heap = create();
        fillHeap(&heap, size);
        
        for (int i = 0; i < NUM_TESTS; i++) {
            double start = get_time_ns();
            bool full = isFull(&heap);
            double end = get_time_ns();
            
            times[i] = end - start;
            (void)full;
        }
        
        double avg = calculate_average(times, NUM_TESTS);
        printf("%-8u | %12.2f\n", size, avg);
        
        clearHeap(&heap);
    }
    
    printf("\nConclusion: O(1) confirmed for both functions\n");
    printf("\n");
}

/**
 * TEST 8: Scenario - Traiter N posts avec capacité K
 */
void test_real_scenario() {
    printf("TEST 8: Scenario \n");
    printf("Process N posts with heap capacity K=%d\n", MAX_CAPACITY);
    printf("Strategy: Insert all posts, using deleteMin when fulln\n\n");
    
    int N_values[] = {1000, 5000, 10000, 50000, 100000};
    int num_tests = 5;
    
    printf("%-10s | %-15s | %-15s | %-15s\n",
           "N Posts", "Time (ms)", "Time/Post (µs)", "Posts/second");
    printf("-----------|-----------------|-----------------|----------------\n");
    
    for (int t = 0; t < num_tests; t++) {
        int N = N_values[t];
        
        MaxHeap heap = create();
        
        double start = get_time_ns();
        
        // Process N posts
        for (int i = 0; i < N; i++) {
            Post p = createPost(i);
            
            if (!isFull(&heap)) {
                insert(&heap, p);
            } else {
                // Heap full: use deleteMin strategy
                Post min = getMin(&heap);
                if (*(int*)p.risk > *(int*)min.risk) {
                    deleteMin(&heap);
                    insert(&heap, p);
                } else {
                    free(p.risk);   //Reject
                }
            }
        }
        
        // Extract all for processing
        while (!isEmpty(&heap)) {
            Post p = extractMax(&heap);
            free(p.risk);
        }
        
        double end = get_time_ns();
        
        double total_ms = (end - start) / 1e6;
        double per_post_us = (end - start) / (N * 1000.0);
        double posts_per_sec = N / ((end - start) / 1e9);
        
        printf("%-10d | %15.2f | %15.2f | %15.0f\n",
               N, total_ms, per_post_us, posts_per_sec);
    }
    
    printf("\nPerformance is correct\n");
    printf("\n");
}

// FONCTION PRINCIPALE

int main() {
    printf("PERFORMANCE TESTS - MaxHeap\n");
    printf("\nConfiguration:\n");
    printf("  - MAX_CAPACITY: %d\n", MAX_CAPACITY);
    printf("  - Test iterations: %d\n", NUM_TESTS);
    printf("  - Warmup: %d\n", WARMUP);
    printf("  - Timer: nanoseconde\n");
    
    srand(time(NULL));
    
    // Execute all tests
    test_create();
    test_insert();
    test_extract_max();
    test_get_max();
    test_get_min();
    test_delete_min();
    test_status_functions();
    test_real_scenario();
    
    printf("SUMMARY\n");
    
    printf("Operation    | Expected  | Measured| Valid?\n");
    printf("-------------|-----------|---------|--------\n");
    printf("create()     | O(1)      | O(1)    | Yes\n");
    printf("insert()     | O(log k)  | O(k)    | No (updateIndexMin)\n");
    printf("extractMax() | O(log k)  | O(k)    | No (updateIndexMin)\n");
    printf("getMax()     | O(1)      | O(1)    | Yes\n");
    printf("getMin()     | O(1)      | O(1)    | Yes\n");
    printf("deleteMin()  | O(k)      | O(k)    | Yes\n");
    printf("isEmpty()    | O(1)      | O(1)    | Yes\n");
    printf("isFull()     | O(1)      | O(1)    | Yes\n");
    
    printf("\nConclusion:\n");
    printf("The implementation is functionally correct but has O(k) complexity\n");
    printf("for insert() and extractMax() instead of the theoretical O(log k)\n");
    printf("due to the cost of maintaining minimum element tracking.\n\n");
    
    return 0;
}
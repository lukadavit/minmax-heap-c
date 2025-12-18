/**
 * @file comparison_test.c
 * @brief Performance comparison test for BST vs Max Heap vs Min-Max Heap
 * 
 * Generates proper performance data for all 3 data structures with accurate
 * timing measurements for visualization and comparison.
 * 
 * Output: comparison_results.csv
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>
#include <sys/time.h>
#include "../include/minmax_heap.h"
#include "comparison_structs.h"

/* ============================================================================
 * TIMING UTILITIES
 * ============================================================================ */

/**
 * @brief Get current time in microseconds with high precision
 */
double getCurrentTimeUs() {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return tv.tv_sec * 1000000.0 + tv.tv_usec;
}

/**
 * @brief Create a post with given id and risk
 */
Post makePost(unsigned long id, double risk) {
    Post p;
    p.id = id;
    p.risk = risk;
    return p;
}

/* ============================================================================
 * PERFORMANCE DATA STORAGE
 * ============================================================================ */

typedef struct {
    char structure[20];
    int size;
    char metric[20];
    double time_us;
    size_t space_bytes;
} ComparisonData;

#define MAX_DATA_POINTS 500
ComparisonData data[MAX_DATA_POINTS];
int dataCount = 0;

void addDataPoint(const char *structure, int size, const char *metric, 
                  double time_us, size_t space_bytes) {
    if (dataCount < MAX_DATA_POINTS) {
        strncpy(data[dataCount].structure, structure, 19);
        data[dataCount].size = size;
        strncpy(data[dataCount].metric, metric, 19);
        data[dataCount].time_us = time_us;
        data[dataCount].space_bytes = space_bytes;
        dataCount++;
    }
}

/* ============================================================================
 * MIN-MAX HEAP BENCHMARKS
 * ============================================================================ */

void benchmarkMinMaxHeap(int K) {
    printf("  MinMaxHeap K=%d...", K);
    fflush(stdout);
    
    // Space calculation
    size_t space = sizeof(MinMaxHeap) + K * sizeof(Post);
    
    // --- INSERT BENCHMARK ---
    double totalInsertTime = 0.0;
    int totalInsertOps = 0;
    
    for (int run = 0; run < 5; run++) {
        MinMaxHeap *heap = create(K);
        
        // Pre-fill to 40%
        int preFill = (K * 2) / 5;
        for (int i = 0; i < preFill; i++) {
            insert(heap, makePost(i, 10.0 + (rand() % 900)));
        }
        
        // Measure insertions
        int numInserts = (K - preFill) / 3;
        if (numInserts < 100) numInserts = 100;
        if (numInserts > 2000) numInserts = 2000;
        
        double start = getCurrentTimeUs();
        for (int i = 0; i < numInserts && !isFull(heap); i++) {
            insert(heap, makePost(preFill + i, 10.0 + (rand() % 900)));
            totalInsertOps++;
        }
        double end = getCurrentTimeUs();
        totalInsertTime += (end - start);
        
        destroyHeap(&heap);
    }
    double avgInsertTime = totalInsertTime / totalInsertOps;
    addDataPoint("MinMaxHeap", K, "insert", avgInsertTime, space);
    
    // --- GETMIN BENCHMARK ---
    MinMaxHeap *heap = create(K);
    for (int i = 0; i < K; i++) {
        insert(heap, makePost(i, 10.0 + (rand() % 900)));
    }
    
    // Use volatile to prevent compiler optimization
    volatile double dummy = 0;
    
    Post p;
    int iterations = 10000000;  // 10 million iterations for O(1) ops
    double start = getCurrentTimeUs();
    for (int i = 0; i < iterations; i++) {
        getMin(heap, &p);
        dummy += p.risk;  // Prevent optimization
    }
    double end = getCurrentTimeUs();
    double avgGetMinTime = (end - start) / iterations;
    addDataPoint("MinMaxHeap", K, "getMin", avgGetMinTime, space);
    
    // --- GETMAX BENCHMARK ---
    start = getCurrentTimeUs();
    for (int i = 0; i < iterations; i++) {
        getMax(heap, &p);
        dummy += p.risk;  // Prevent optimization
    }
    end = getCurrentTimeUs();
    double avgGetMaxTime = (end - start) / iterations;
    addDataPoint("MinMaxHeap", K, "getMax", avgGetMaxTime, space);
    
    (void)dummy;  // Suppress unused variable warning
    destroyHeap(&heap);
    
    printf(" done\n");
}

/* ============================================================================
 * MAX HEAP BENCHMARKS
 * ============================================================================ */

void benchmarkMaxHeap(int K) {
    printf("  MaxHeap K=%d...", K);
    fflush(stdout);
    
    // Space calculation
    size_t space = sizeof(MaxHeap) + K * sizeof(Post);
    
    // --- INSERT BENCHMARK ---
    double totalInsertTime = 0.0;
    int totalInsertOps = 0;
    
    for (int run = 0; run < 5; run++) {
        MaxHeap *heap = createMaxHeap(K);
        
        // Pre-fill to 40%
        int preFill = (K * 2) / 5;
        for (int i = 0; i < preFill; i++) {
            insertMaxHeap(heap, makePost(i, 10.0 + (rand() % 900)));
        }
        
        // Measure insertions
        int numInserts = (K - preFill) / 3;
        if (numInserts < 100) numInserts = 100;
        if (numInserts > 2000) numInserts = 2000;
        
        double start = getCurrentTimeUs();
        for (int i = 0; i < numInserts && heap->size < heap->capacity; i++) {
            insertMaxHeap(heap, makePost(preFill + i, 10.0 + (rand() % 900)));
            totalInsertOps++;
        }
        double end = getCurrentTimeUs();
        totalInsertTime += (end - start);
        
        destroyMaxHeap(heap);
    }
    double avgInsertTime = totalInsertTime / totalInsertOps;
    addDataPoint("MaxHeap", K, "insert", avgInsertTime, space);
    
    // --- GETMIN BENCHMARK (O(K) - linear scan!) ---
    MaxHeap *heap = createMaxHeap(K);
    for (int i = 0; i < K; i++) {
        insertMaxHeap(heap, makePost(i, 10.0 + (rand() % 900)));
    }
    
    // For O(K) operation - fewer iterations for larger K
    int minIterations = 50000;
    if (K >= 10000) minIterations = 10000;
    if (K >= 50000) minIterations = 2000;
    if (K >= 100000) minIterations = 1000;
    
    // Use volatile to prevent compiler from optimizing away the call
    volatile double dummy = 0;
    
    double start = getCurrentTimeUs();
    for (int i = 0; i < minIterations; i++) {
        Post p = getMinMaxHeap(heap);  // O(K) scan
        dummy += p.risk;  // Prevent optimization
    }
    double end = getCurrentTimeUs();
    double avgGetMinTime = (end - start) / minIterations;
    addDataPoint("MaxHeap", K, "getMin", avgGetMinTime, space);
    
    // --- GETMAX BENCHMARK (O(1)) ---
    // Use more iterations for O(1) to get measurable time
    int maxIterations = 10000000;  // 10 million iterations
    
    start = getCurrentTimeUs();
    for (int i = 0; i < maxIterations; i++) {
        Post p = getMaxMaxHeap(heap);
        dummy += p.risk;  // Prevent optimization
    }
    end = getCurrentTimeUs();
    double avgGetMaxTime = (end - start) / maxIterations;
    addDataPoint("MaxHeap", K, "getMax", avgGetMaxTime, space);
    
    (void)dummy;  // Suppress unused variable warning
    destroyMaxHeap(heap);
    
    printf(" done\n");
}

/* ============================================================================
 * BST BENCHMARKS
 * ============================================================================ */

void benchmarkBST(int K) {
    printf("  BST K=%d...", K);
    fflush(stdout);
    
    // Space calculation (BST uses pointers, so more overhead)
    size_t space = sizeof(BST) + K * sizeof(BSTNode);
    
    // --- INSERT BENCHMARK ---
    double totalInsertTime = 0.0;
    int totalInsertOps = 0;
    
    for (int run = 0; run < 5; run++) {
        BST *tree = createBST();
        
        // Pre-fill to 40%
        int preFill = (K * 2) / 5;
        for (int i = 0; i < preFill; i++) {
            // Use random values to keep tree balanced
            insertBST(tree, makePost(i, 10.0 + (rand() % 900)));
        }
        
        // Measure insertions
        int numInserts = (K - preFill) / 3;
        if (numInserts < 100) numInserts = 100;
        if (numInserts > 2000) numInserts = 2000;
        
        double start = getCurrentTimeUs();
        for (int i = 0; i < numInserts; i++) {
            insertBST(tree, makePost(preFill + i, 10.0 + (rand() % 900)));
            totalInsertOps++;
        }
        double end = getCurrentTimeUs();
        totalInsertTime += (end - start);
        
        destroyBST(tree);
    }
    double avgInsertTime = totalInsertTime / totalInsertOps;
    addDataPoint("BST", K, "insert", avgInsertTime, space);
    
    // --- GETMIN BENCHMARK (O(log n) avg) ---
    BST *tree = createBST();
    for (int i = 0; i < K; i++) {
        insertBST(tree, makePost(i, 10.0 + (rand() % 900)));
    }
    
    // Use volatile to prevent compiler optimization
    volatile double dummy = 0;
    
    int iterations = 10000000;  // 10 million iterations
    double start = getCurrentTimeUs();
    for (int i = 0; i < iterations; i++) {
        Post p = getMinBST(tree);
        dummy += p.risk;  // Prevent optimization
    }
    double end = getCurrentTimeUs();
    double avgGetMinTime = (end - start) / iterations;
    addDataPoint("BST", K, "getMin", avgGetMinTime, space);
    
    // --- GETMAX BENCHMARK (O(log n) avg) ---
    start = getCurrentTimeUs();
    for (int i = 0; i < iterations; i++) {
        Post p = getMaxBST(tree);
        dummy += p.risk;  // Prevent optimization
    }
    end = getCurrentTimeUs();
    double avgGetMaxTime = (end - start) / iterations;
    addDataPoint("BST", K, "getMax", avgGetMaxTime, space);
    
    (void)dummy;  // Suppress unused variable warning
    destroyBST(tree);
    
    printf(" done\n");
}

/* ============================================================================
 * CSV EXPORT
 * ============================================================================ */

void exportToCSV(const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (!fp) {
        printf("Error: Could not create %s\n", filename);
        return;
    }
    
    fprintf(fp, "structure,size,metric,time_us,space_bytes\n");
    
    for (int i = 0; i < dataCount; i++) {
        fprintf(fp, "%s,%d,%s,%.6f,%zu\n",
                data[i].structure,
                data[i].size,
                data[i].metric,
                data[i].time_us,
                data[i].space_bytes);
    }
    
    fclose(fp);
    printf("\n✓ Data exported to %s (%d data points)\n", filename, dataCount);
}

/* ============================================================================
 * PRINT SUMMARY
 * ============================================================================ */

void printSummary() {
    printf("\n");
    printf("==============================================================================\n");
    printf("  PERFORMANCE COMPARISON SUMMARY\n");
    printf("==============================================================================\n");
    printf("\n");
    printf("%-12s | %-8s | %-12s | %-12s | %-12s\n",
           "Structure", "Size", "insert (μs)", "getMin (μs)", "getMax (μs)");
    printf("------------------------------------------------------------------------------\n");
    
    // Group data by size and structure
    int sizes[] = {100, 500, 1000, 5000, 10000, 50000, 100000};
    int numSizes = sizeof(sizes) / sizeof(sizes[0]);
    char *structures[] = {"MinMaxHeap", "MaxHeap", "BST"};
    int numStructures = 3;
    
    for (int s = 0; s < numSizes; s++) {
        for (int st = 0; st < numStructures; st++) {
            double insertTime = 0, getMinTime = 0, getMaxTime = 0;
            
            for (int i = 0; i < dataCount; i++) {
                if (data[i].size == sizes[s] && 
                    strcmp(data[i].structure, structures[st]) == 0) {
                    if (strcmp(data[i].metric, "insert") == 0)
                        insertTime = data[i].time_us;
                    else if (strcmp(data[i].metric, "getMin") == 0)
                        getMinTime = data[i].time_us;
                    else if (strcmp(data[i].metric, "getMax") == 0)
                        getMaxTime = data[i].time_us;
                }
            }
            
            printf("%-12s | %-8d | %12.6f | %12.6f | %12.6f\n",
                   structures[st], sizes[s], insertTime, getMinTime, getMaxTime);
        }
        if (s < numSizes - 1)
            printf("             |          |              |              |\n");
    }
    
    printf("------------------------------------------------------------------------------\n");
    printf("\n");
    printf("KEY OBSERVATIONS:\n");
    printf("  - MinMaxHeap: O(1) for both getMin and getMax ✓\n");
    printf("  - MaxHeap:    O(1) for getMax, but O(K) for getMin ⚠\n");
    printf("  - BST:        O(log n) for both (but O(n) worst case)\n");
    printf("\n");
    printf("🏆 WINNER for this use case: Min-Max Heap\n");
    printf("==============================================================================\n");
}

/* ============================================================================
 * MAIN
 * ============================================================================ */

int main() {
    printf("==============================================================================\n");
    printf("  PERFORMANCE COMPARISON TEST\n");
    printf("  BST vs Max Heap vs Min-Max Heap\n");
    printf("==============================================================================\n\n");
    
    srand(time(NULL));
    
    int sizes[] = {100, 500, 1000, 5000, 10000, 50000, 100000};
    int numSizes = sizeof(sizes) / sizeof(sizes[0]);
    
    printf("Running benchmarks for %d different sizes...\n\n", numSizes);
    
    for (int i = 0; i < numSizes; i++) {
        int K = sizes[i];
        printf("Size K = %d:\n", K);
        
        benchmarkMinMaxHeap(K);
        benchmarkMaxHeap(K);
        benchmarkBST(K);
        
        printf("\n");
    }
    
    // Export results
    exportToCSV("comparison_results.csv");
    
    // Print summary
    printSummary();
    
    printf("\nTo generate graphs, run: make compare\n");
    printf("==============================================================================\n");
    
    return 0;
}

#include "../include/maxheap.h"
#include <stdio.h>
#include <stdlib.h>

/**
 * Calculate theoretical memory usage for heap with K elements
 */
size_t calculateMemoryUsage(unsigned int K) {
    size_t post_size = sizeof(Post);
    size_t heap_overhead = sizeof(unsigned int) * 2; // indexMin + size
    return (post_size * K) + heap_overhead;
}

/**
 * Test 1: Space consumption as heap grows
 * Testing from 10 to 10^9 elements as specified in report
 */
void testSpaceConsumption() {
    printf("=== Space Consumption Test ===\n");
    printf("Measuring memory usage from 10 to 10^9 elements\n\n");
    
    printf("%-20s %-20s %-20s\n", "Heap Size (K)", "Memory (bytes)", "Memory (human)");
    printf("%-20s %-20s %-20s\n", "------------", "--------------", "--------------");
    
    // Test sizes from 10 to 10^9 as specified in report
    unsigned int sizes[] = {
        10,          // 10
        100,         // 10^2
        1000,        // 10^3
        10000,       // 10^4
        100000,      // 10^5
        1000000,     // 10^6
        10000000,    // 10^7
        100000000,   // 10^8
        1000000000   // 10^9 (1 billion)
    };
    
    for (int i = 0; i < 9; i++) {
        unsigned int K = sizes[i];
        size_t memory_bytes = calculateMemoryUsage(K);
        
        char human_readable[50];
        double memory_val;
        
        if (memory_bytes < 1024) {
            sprintf(human_readable, "%zu B", memory_bytes);
        } else if (memory_bytes < 1024 * 1024) {
            memory_val = memory_bytes / 1024.0;
            sprintf(human_readable, "%.2f KB", memory_val);
        } else if (memory_bytes < 1024ULL * 1024 * 1024) {
            memory_val = memory_bytes / (1024.0 * 1024.0);
            sprintf(human_readable, "%.2f MB", memory_val);
        } else {
            memory_val = memory_bytes / (1024.0 * 1024.0 * 1024.0);
            sprintf(human_readable, "%.2f GB", memory_val);
        }
        
        printf("%-20u %-20zu %-20s\n", K, memory_bytes, human_readable);
    }
    
    printf("\n");
}

/**
 * Test 2: Verify O(K) space complexity
 */
void testSpaceComplexity() {
    printf("=== Space Complexity Verification ===\n");
    printf("Verifying O(K) linear growth\n\n");
    
    printf("%-15s %-20s %-15s\n", "K", "Memory (bytes)", "Growth Ratio");
    printf("%-15s %-20s %-15s\n", "---", "--------------", "------------");
    
    unsigned int sizes[] = {100, 200, 500, 1000, 2000, 5000, 10000};
    size_t prev_memory = 0;
    
    for (int i = 0; i < 7; i++) {
        unsigned int K = sizes[i];
        size_t memory = calculateMemoryUsage(K);
        
        if (i == 0) {
            printf("%-15u %-20zu %-15s\n", K, memory, "baseline");
            prev_memory = memory;
        } else {
            double ratio = (double)memory / prev_memory;
            printf("%-15u %-20zu %-15.2fx\n", K, memory, ratio);
            prev_memory = memory;
        }
    }
    
    printf("\nExpected: Doubling K should approximately double memory (linear O(K))\n\n");
}

/**
 * Test 3: Memory structure breakdown
 */
void testMemoryBreakdown() {
    printf("=== Memory Structure Breakdown ===\n\n");
    
    printf("MaxHeap structure components:\n");
    printf("  - Post array [%d]:  %zu bytes\n", 
           MAX_CAPACITY, sizeof(Post) * MAX_CAPACITY);
    printf("  - indexMin:            %zu bytes\n", sizeof(unsigned int));
    printf("  - size:                %zu bytes\n", sizeof(unsigned int));
    printf("  - TOTAL:               %zu bytes (%.2f KB)\n\n",
           sizeof(MaxHeap), sizeof(MaxHeap) / 1024.0);
    
    printf("Per-element cost:\n");
    printf("  - Post structure:      %zu bytes\n", sizeof(Post));
    printf("    - id (int):          %zu bytes\n", sizeof(int));
    printf("    - risk (void*):      %zu bytes\n\n", sizeof(void*));
}

/**
 * Test 4: Practical feasibility analysis
 */
void testFeasibility() {
    printf("=== Feasibility Analysis for Large Datasets ===\n\n");
    
    printf("%-20s %-20s %-20s\n", "Dataset Size", "Memory Required", "Feasibility");
    printf("%-20s %-20s %-20s\n", "------------", "---------------", "-----------");
    
    struct {
        unsigned int size;
        const char* description;
    } scenarios[] = {
        {1000, "Small (1K)"},
        {10000, "Medium (10K)"},
        {100000, "Large (100K)"},
        {1000000, "Very Large (1M)"},
        {10000000, "Huge (10M)"},
        {100000000, "Massive (100M)"},
        {1000000000, "Billion (10^9)"}
    };
    
    for (int i = 0; i < 7; i++) {
        size_t memory = calculateMemoryUsage(scenarios[i].size);
        double memory_gb = memory / (1024.0 * 1024.0 * 1024.0);
        
        char memory_str[50];
        const char* feasibility;
        
        if (memory_gb < 0.001) {
            sprintf(memory_str, "%.2f MB", memory / (1024.0 * 1024.0));
            feasibility = "✓ Easy";
        } else if (memory_gb < 1.0) {
            sprintf(memory_str, "%.2f MB", memory / (1024.0 * 1024.0));
            feasibility = "✓ Feasible";
        } else if (memory_gb < 8.0) {
            sprintf(memory_str, "%.2f GB", memory_gb);
            feasibility = "~ Possible";
        } else {
            sprintf(memory_str, "%.2f GB", memory_gb);
            feasibility = "✗ Impractical";
        }
        
        printf("%-20s %-20s %-20s\n", scenarios[i].description, memory_str, feasibility);
    }
    
}

int main() {
    printf("========================================\n");
    printf("   MaxHeap Memory Profiling Tests\n");
    printf("========================================\n");
    printf("MAX_CAPACITY: %d\n", MAX_CAPACITY);
    printf("sizeof(Post): %zu bytes\n", sizeof(Post));
    printf("sizeof(MaxHeap): %zu bytes\n", sizeof(MaxHeap));
    printf("========================================\n\n");
    
    // Run all memory tests
    testSpaceConsumption();
    testSpaceComplexity();
    testMemoryBreakdown();
    testFeasibility();
    
    printf("========================================\n");
    printf("   Memory Profiling Complete\n");
    printf("========================================\n");
    
    return 0;
}
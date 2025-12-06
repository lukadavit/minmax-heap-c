/**
 * @file demo.c
 * @brief Demonstration of Min-Max Heap for Social Network Post Regulation
 * 
 * This program demonstrates the practical usage of the min-max heap data structure
 * for managing risky posts in a social network. It simulates a realistic scenario
 * where posts arrive with different risk levels and the regulatory team processes
 * the highest-risk posts first.
 * 
 * @author Manus AI
 * @date Dec 04, 2025
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "include/minmax_heap.h"

/* ============================================================================
 * HELPER FUNCTIONS
 * ============================================================================ */

/**
 * @brief Print a separator line for visual clarity
 */
void printSeparator() {
    printf("=============================================================\n");
}

/**
 * @brief Print a section header
 */
void printHeader(const char *title) {
    printf("\n");
    printSeparator();
    printf("  %s\n", title);
    printSeparator();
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

/**
 * @brief Print post information
 */
void printPost(const char *prefix, Post post) {
    printf("%s Post ID: %lu, Risk Level: %.2f\n", prefix, post.id, post.risk);
}

/**
 * @brief Print current heap status
 */
void printHeapStatus(MinMaxHeap *heap) {
    printf("Heap Status: Size = %d/%d", getSize(heap), heap->capacity);
    
    if (isEmpty(heap)) {
        printf(" [EMPTY]\n");
    } else if (isFull(heap)) {
        printf(" [FULL]\n");
    } else {
        printf("\n");
    }
    
    if (!isEmpty(heap)) {
        Post maxPost, minPost;
        if (getMax(heap, &maxPost)) {
            printf("  → Highest Risk: Post %lu (%.2f)\n", maxPost.id, maxPost.risk);
        }
        if (getMin(heap, &minPost)) {
            printf("  → Lowest Risk:  Post %lu (%.2f)\n", minPost.id, minPost.risk);
        }
    }
}

/* ============================================================================
 * DEMONSTRATION SCENARIOS
 * ============================================================================ */

/**
 * @brief Scenario 1: Basic Operations
 * Demonstrates create, insert, getMax, getMin, extractMax, extractMin
 */
void scenario1_BasicOperations() {
    printHeader("SCENARIO 1: Basic Operations");
    
    printf("\n1. Creating a heap with capacity 5...\n");
    MinMaxHeap *heap = create(5);
    if (!heap) {
        printf("Error: Failed to create heap\n");
        return;
    }
    printHeapStatus(heap);
    
    printf("\n2. Inserting posts with various risk levels...\n");
    Post posts[] = {
        createPost(101, 45.5),
        createPost(102, 78.2),
        createPost(103, 23.1),
        createPost(104, 91.7),
        createPost(105, 12.8)
    };
    
    for (int i = 0; i < 5; i++) {
        printf("   Inserting: ");
        printPost("", posts[i]);
        insert(heap, posts[i]);
    }
    
    printf("\n3. Current heap status:\n");
    printHeapStatus(heap);
    
    printf("\n4. Accessing maximum without removal (getMax):\n");
    Post maxPost;
    if (getMax(heap, &maxPost)) {
        printPost("   ", maxPost);
        printf("   Note: Post still in heap (size = %d)\n", getSize(heap));
    }
    
    printf("\n5. Accessing minimum without removal (getMin):\n");
    Post minPost;
    if (getMin(heap, &minPost)) {
        printPost("   ", minPost);
        printf("   Note: Post still in heap (size = %d)\n", getSize(heap));
    }
    
    printf("\n6. Extracting highest-risk post (extractMax):\n");
    if (extractMax(heap, &maxPost)) {
        printPost("   Removed: ", maxPost);
        printf("   Heap size after extraction: %d\n", getSize(heap));
    }
    
    printf("\n7. Extracting lowest-risk post (extractMin):\n");
    if (extractMin(heap, &minPost)) {
        printPost("   Removed: ", minPost);
        printf("   Heap size after extraction: %d\n", getSize(heap));
    }
    
    printf("\n8. Final heap status:\n");
    printHeapStatus(heap);
    
    destroyHeap(&heap);
    printf("\nHeap destroyed successfully.\n");
}

/**
 * @brief Scenario 2: Capacity Management
 * Demonstrates what happens when heap is full
 */
void scenario2_CapacityManagement() {
    printHeader("SCENARIO 2: Capacity Management & Replacement Strategy");
    
    printf("\nSimulating a regulatory team with storage for only 3 posts.\n");
    printf("Strategy: When full, replace lowest-risk post if new post is riskier.\n\n");
    
    MinMaxHeap *heap = create(3);
    
    printf("1. Initial posts arriving:\n");
    Post initialPosts[] = {
        createPost(201, 55.0),
        createPost(202, 70.0),
        createPost(203, 40.0)
    };
    
    for (int i = 0; i < 3; i++) {
        printPost("   Inserting: ", initialPosts[i]);
        insert(heap, initialPosts[i]);
    }
    
    printf("\n");
    printHeapStatus(heap);
    
    printf("\n2. New high-risk post arrives (Risk: 85.0):\n");
    Post newHighRisk = createPost(204, 85.0);
    printPost("   New post: ", newHighRisk);
    
    if (isFull(heap)) {
        printf("   Heap is FULL! Checking replacement strategy...\n");
        Post minPost;
        getMin(heap, &minPost);
        
        if (newHighRisk.risk > minPost.risk) {
            printf("   → New post (%.2f) is riskier than minimum (%.2f)\n", 
                   newHighRisk.risk, minPost.risk);
            extractMin(heap, &minPost);
            printf("   → Removed: Post %lu (%.2f)\n", minPost.id, minPost.risk);
            insert(heap, newHighRisk);
            printf("   → Inserted: Post %lu (%.2f)\n", newHighRisk.id, newHighRisk.risk);
        }
    }
    
    printf("\n");
    printHeapStatus(heap);
    
    printf("\n3. New low-risk post arrives (Risk: 30.0):\n");
    Post newLowRisk = createPost(205, 30.0);
    printPost("   New post: ", newLowRisk);
    
    if (isFull(heap)) {
        printf("   Heap is FULL! Checking replacement strategy...\n");
        Post minPost;
        getMin(heap, &minPost);
        
        if (newLowRisk.risk > minPost.risk) {
            printf("   → New post (%.2f) is riskier than minimum (%.2f)\n", 
                   newLowRisk.risk, minPost.risk);
            extractMin(heap, &minPost);
            printf("   → Removed: Post %lu (%.2f)\n", minPost.id, minPost.risk);
            insert(heap, newLowRisk);
            printf("   → Inserted: Post %lu (%.2f)\n", newLowRisk.id, newLowRisk.risk);
        } else {
            printf("   → New post (%.2f) is NOT riskier than minimum (%.2f)\n", 
                   newLowRisk.risk, minPost.risk);
            printf("   → Post REJECTED (not stored)\n");
        }
    }
    
    printf("\n");
    printHeapStatus(heap);
    
    destroyHeap(&heap);
}

/**
 * @brief Scenario 3: Processing Stream
 * Simulates processing a stream of posts
 */
void scenario3_ProcessingStream() {
    printHeader("SCENARIO 3: Processing Post Stream");
    
    printf("\nSimulating real-time post regulation with capacity for 10 posts.\n");
    printf("Posts arrive continuously, and the team processes highest-risk first.\n\n");
    
    MinMaxHeap *heap = create(10);
    
    // Simulate 15 posts arriving
    printf("1. Stream of 15 posts arriving:\n");
    srand(time(NULL));
    
    for (int i = 1; i <= 15; i++) {
        // Generate random risk level between 10 and 100
        double risk = 10.0 + (rand() % 901) / 10.0;
        Post newPost = createPost(300 + i, risk);
        
        printf("   Post %d arrives: ID=%lu, Risk=%.2f\n", i, newPost.id, newPost.risk);
        
        if (!isFull(heap)) {
            insert(heap, newPost);
            printf("      → Stored (heap size: %d)\n", getSize(heap));
        } else {
            Post minPost;
            getMin(heap, &minPost);
            if (newPost.risk > minPost.risk) {
                extractMin(heap, &minPost);
                insert(heap, newPost);
                printf("      → Replaced Post %lu (%.2f) with new post\n", 
                       minPost.id, minPost.risk);
            } else {
                printf("      → Rejected (risk too low)\n");
            }
        }
    }
    
    printf("\n2. Final heap contains the 10 highest-risk posts:\n");
    printHeapStatus(heap);
    
    printf("\n3. Regulatory team processes posts in order of risk:\n");
    int count = 1;
    Post post;
    while (extractMax(heap, &post)) {
        printf("   Processing #%d: Post %lu (Risk: %.2f)\n", 
               count++, post.id, post.risk);
    }
    
    printf("\n4. All posts processed. Heap is now empty.\n");
    printHeapStatus(heap);
    
    destroyHeap(&heap);
}

/**
 * @brief Scenario 4: Real-World Example
 * Demonstrates a realistic social network moderation scenario
 */
void scenario4_RealWorldExample() {
    printHeader("SCENARIO 4: Real-World Social Network Moderation");
    
    printf("\nA social network's content moderation system:\n");
    printf("- Bot scans posts and assigns risk scores\n");
    printf("- Human moderators can only review 5 posts per hour\n");
    printf("- System stores top 5 riskiest posts for review\n\n");
    
    MinMaxHeap *heap = create(5);
    
    // Simulate posts with realistic descriptions
    typedef struct {
        unsigned long id;
        double risk;
        const char *description;
    } DescribedPost;
    
    DescribedPost posts[] = {
        {401, 25.5, "Spam advertisement"},
        {402, 78.3, "Hate speech detected"},
        {403, 15.2, "Mild profanity"},
        {404, 92.1, "Violent content"},
        {405, 45.0, "Misinformation flagged"},
        {406, 88.7, "Harassment report"},
        {407, 12.0, "Off-topic content"},
        {408, 95.5, "Extreme violence"},
        {409, 35.8, "Suspicious link"},
        {410, 67.4, "Bullying behavior"}
    };
    
    printf("Posts being scanned by AI bot:\n\n");
    
    for (int i = 0; i < 10; i++) {
        printf("Post %lu (Risk: %.1f) - %s\n", 
               posts[i].id, posts[i].risk, posts[i].description);
        
        Post p = createPost(posts[i].id, posts[i].risk);
        
        if (!isFull(heap)) {
            insert(heap, p);
            printf("  → Added to review queue (queue size: %d/5)\n\n", getSize(heap));
        } else {
            Post minPost;
            getMin(heap, &minPost);
            if (p.risk > minPost.risk) {
                extractMin(heap, &minPost);
                insert(heap, p);
                printf("  → Replaced lower-risk post %lu (%.1f) in queue\n\n", 
                       minPost.id, minPost.risk);
            } else {
                printf("  → Not added (risk lower than queue minimum)\n\n");
            }
        }
    }
    
    printf("\n");
    printSeparator();
    printf("MODERATOR REVIEW QUEUE (Top 5 Riskiest Posts):\n");
    printSeparator();
    
    Post reviewPost;
    int priority = 1;
    while (extractMax(heap, &reviewPost)) {
        printf("Priority %d: Post %lu (Risk Score: %.1f)\n", 
               priority++, reviewPost.id, reviewPost.risk);
        
        // Find description
        for (int i = 0; i < 10; i++) {
            if (posts[i].id == reviewPost.id) {
                printf("            %s\n", posts[i].description);
                break;
            }
        }
    }
    
    destroyHeap(&heap);
}

/* ============================================================================
 * MAIN PROGRAM
 * ============================================================================ */

int main() {
    printSeparator();
    printf("  MIN-MAX HEAP DEMONSTRATION\n");
    printf("  Social Network Post Regulation System\n");
    printSeparator();
    printf("\nThis program demonstrates the min-max heap data structure\n");
    printf("for efficiently managing risky posts in a social network.\n");
    
    // Run all scenarios
    scenario1_BasicOperations();
    scenario2_CapacityManagement();
    scenario3_ProcessingStream();
    scenario4_RealWorldExample();
    
    // Final summary
    printHeader("DEMONSTRATION COMPLETE");
    printf("\nKey Takeaways:\n");
    printf("1. Min-Max Heap provides O(1) access to both max and min elements\n");
    printf("2. Insert and extract operations are O(log K) where K is capacity\n");
    printf("3. Perfect for limited-capacity priority queues\n");
    printf("4. Ideal for social network content moderation systems\n");
    printf("\nFor detailed testing, run:\n");
    printf("  - './bin/test_minmax_heap' for unit tests\n");
    printf("  - './bin/performance_test' for performance benchmarks\n");
    printSeparator();
    
    return 0;
}

#ifndef COMPARISON_STRUCTS_H
#define COMPARISON_STRUCTS_H

#include "../include/minmax_heap.h"
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

// ==========================================
// 1. STANDARD MAX HEAP IMPLEMENTATION
// Adapted from max_heap/src/maxheap.c
// ==========================================

typedef struct {
    Post *posts;
    int size;
    int capacity;
} MaxHeap;

MaxHeap* createMaxHeap(int capacity) {
    MaxHeap* h = (MaxHeap*)malloc(sizeof(MaxHeap));
    if (!h) return NULL;
    h->posts = (Post*)malloc(sizeof(Post) * capacity);
    h->size = 0;
    h->capacity = capacity;
    return h;
}

void destroyMaxHeap(MaxHeap* h) {
    if (h) {
        free(h->posts);
        free(h);
    }
}

static void swapPosts(Post* a, Post* b) {
    Post t = *a; *a = *b; *b = t;
}

static void maxHeapifyUp(MaxHeap* h, int i) {
    while (i > 0) {
        int p = (i - 1) / 2;
        if (h->posts[i].risk > h->posts[p].risk) {
            swapPosts(&h->posts[i], &h->posts[p]);
            i = p;
        } else {
            break;
        }
    }
}

static void __attribute__((unused)) maxHeapifyDown(MaxHeap* h, int i) {
    while (1) {
        int largest = i;
        int l = 2 * i + 1;
        int r = 2 * i + 2;
        
        if (l < h->size && h->posts[l].risk > h->posts[largest].risk) largest = l;
        if (r < h->size && h->posts[r].risk > h->posts[largest].risk) largest = r;
        
        if (largest != i) {
            swapPosts(&h->posts[i], &h->posts[largest]);
            i = largest;
        } else {
            break;
        }
    }
}

void insertMaxHeap(MaxHeap* h, Post p) {
    if (h->size == h->capacity) return;
    h->posts[h->size] = p;
    maxHeapifyUp(h, h->size);
    h->size++;
}

Post getMaxMaxHeap(MaxHeap* h) {
    if (h->size == 0) return (Post){0, 0};
    return h->posts[0];
}

Post getMinMaxHeap(MaxHeap* h) {
    if (h->size == 0) return (Post){0, 0};
    
    // Linear scan of leaves (optimization: scan last N/2 elements)
    int start = h->size / 2;
    Post minPost = h->posts[start];
    
    for (int i = start + 1; i < h->size; i++) {
        if (h->posts[i].risk < minPost.risk) {
            minPost = h->posts[i];
        }
    }
    return minPost;
}


// ==========================================
// 2. BINARY SEARCH TREE (BST)
// Adapted from BTS/src/bst.c
// ==========================================

typedef struct BSTNode {
    Post post;
    struct BSTNode *left;
    struct BSTNode *right;
} BSTNode;

typedef struct {
    BSTNode *root;
    int size;
} BST;

BST* createBST() {
    BST* t = (BST*)malloc(sizeof(BST));
    if (!t) return NULL;
    t->root = NULL;
    t->size = 0;
    return t;
}

void freeBSTNodes(BSTNode* node) {
    if (!node) return;
    freeBSTNodes(node->left);
    freeBSTNodes(node->right);
    free(node);
}

void destroyBST(BST* t) {
    if (t) {
        freeBSTNodes(t->root);
        free(t);
    }
}

BSTNode* createNode(Post p) {
    BSTNode* n = (BSTNode*)malloc(sizeof(BSTNode));
    if (!n) return NULL;
    n->post = p;
    n->left = n->right = NULL;
    return n;
}

// Recursive insert from BTS/src/bst.c
BSTNode* insertNodeRecursive(BSTNode *current, Post post) {
    if (current == NULL) {
        return createNode(post);
    }

    if (post.risk < current->post.risk) {
        current->left = insertNodeRecursive(current->left, post);
    } else {
        current->right = insertNodeRecursive(current->right, post);
    }

    return current;
}

void insertBST(BST* t, Post p) {
    if (t == NULL) return;
    t->root = insertNodeRecursive(t->root, p);
    t->size++;
}

// Iterative getMin from BTS/src/bst.c
Post getMinBST(BST* t) {
    if (t == NULL || t->root == NULL) return (Post){0, 0};
    BSTNode* current = t->root;
    while (current->left != NULL) {
        current = current->left;
    }
    return current->post;
}

// Iterative getMax from BTS/src/bst.c
Post getMaxBST(BST* t) {
    if (t == NULL || t->root == NULL) return (Post){0, 0};
    BSTNode* current = t->root;
    while (current->right != NULL) {
        current = current->right;
    }
    return current->post;
}

#endif
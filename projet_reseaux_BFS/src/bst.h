#ifndef BST_H
#define BST_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct str_post{
    int id;
    void *risk; 
} Post;

typedef struct str_node{
    Post post;
    struct str_node *left;
    struct str_node *right;
}Node;

typedef struct str_bst{
    Node *root;
    unsigned int size;
}*BST;


BST createTree();
void deleteTree(BST tree);

BST insert(BST tree, Post post, int (*compareFunction)(void *a, void *b));
Post *search(BST tree, void *targetRisk, int (*compareFunction)(void *a, void *b));

Post *getMin(BST tree);
Post *getMax(BST tree);

int compareRisksInt(void *a, void *b);
int compareRisksDouble(void *a, void *b);
bool isEmpty(BST tree);

#endif
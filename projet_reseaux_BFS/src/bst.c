#include "bst.h"

BST createTree(){
    BST new = (BST) malloc(sizeof(struct str_bst));
    if(new == NULL){
        fprintf(stderr, "Erreur d'allocation mémoire\n");
        exit(1);
    }

    new->root = NULL;
    new->size = 0;

    return new;
}

void freeNode(Node *node){
    if(node != NULL){
        freeNode(node->left);
        freeNode(node->right);
        free(node);
    }
}

void deleteTree(BST tree){
    if(tree != NULL){
        freeNode(tree->root); 
        free(tree);
    }
}

int compareRisksInt(void *a, void *b){
    int valA = *(int*)a;
    int valB = *(int*)b;
    return valA - valB; 
}

int compareRisksDouble(void *a, void *b){
    double valA = *(double*)a;
    double valB = *(double*)b;
    if (valA < valB) return -1;
    if (valA > valB) return 1;
    return 0;
}

Node* insertNode(Node *current, Post post, int (*compareFunction)(void *a, void *b)){
    if(current == NULL){
        Node *newNode = (Node*) malloc(sizeof(Node));
        if(!newNode){
            fprintf(stderr, "Erreur allocation noeud\n");
            exit(1);
        }
        newNode->post = post;
        newNode->left = NULL;
        newNode->right = NULL;
        return newNode;
    }

    if(compareFunction(post.risk, current->post.risk) < 0){
        current->left = insertNode(current->left, post, compareFunction);
    } else {
        current->right = insertNode(current->right, post, compareFunction);
    }

    return current;
}

BST insert(BST tree, Post post, int (*compareFunction)(void *a, void *b)){
    if(tree == NULL){
        printf("Arbre n'existe pas\n");
        return NULL;
    }

    tree->root = insertNode(tree->root, post, compareFunction);
    tree->size++;
    return tree;
}

Post *search(BST tree, void *targetRisk, int (*compareFunction)(void *a, void *b)){
    if(tree == NULL || tree->root == NULL){
        return NULL;
    }

    Node *current = tree->root;

    while(current != NULL){
        int res = compareFunction(targetRisk, current->post.risk);

        if(res == 0){
            return &current->post;
        } else if(res < 0){
            current = current->left;
        } else {
            current = current->right;
        }
    }

    return NULL;
}

Post *getMin(BST tree){
    if(tree == NULL || tree->root == NULL){
        return NULL;
    }

    Node *current = tree->root;
    while(current->left != NULL){
        current = current->left;
    }
    return &current->post;
}

Post *getMax(BST tree){
    if(tree == NULL || tree->root == NULL){
        return NULL;
    }

    Node *current = tree->root;
    while(current->right != NULL){
        current = current->right;
    }
    return &current->post;
}

bool isEmpty(BST tree){
    return tree->size == 0;
}
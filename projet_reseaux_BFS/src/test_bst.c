#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "bst.h"

Post createMockPost(int id, int riskValue){
    Post p;
    p.id = id;
    p.risk = malloc(sizeof(int));

    if(p.risk == NULL){
        fprintf(stderr, "Erreur fatale: Plus de mémoire pour le test.\n");
        exit(1);
    }
    *(int*)p.risk = riskValue;
    return p;
}

void freeMockRisk(Post p) {
    if (p.risk != NULL) {
        free(p.risk);
    }
}

// 1. TESTS D'ISOLATION

void test_createTree_and_isEmpty() {
    printf("[EN COURS] test_createTree_and_isEmpty... ");

    // Action
    BST tree = createTree();

    // Vérifications (Asserts)
    assert(tree != NULL);           // L'arbre doit exister
    assert(tree->root == NULL);     // La racine doit être vide
    assert(tree->size == 0);        // La taille doit être 0
    assert(isEmpty(tree) == true);  // La fonction isEmpty doit retourner true

    // Nettoyage
    deleteTree(tree);
    
    printf("OK\n");
}

void test_insert_structure() {
    printf("[EN COURS] test_insert_structure... ");

    BST tree = createTree();
    
    // Scénario : 50 (Racine), 30 (Gauche), 70 (Droite)
    Post p1 = createMockPost(1, 50);
    Post p2 = createMockPost(2, 30);
    Post p3 = createMockPost(3, 70);

    // Insertion 1
    insert(tree, p1, compareRisksInt);
    assert(tree->size == 1);
    assert(tree->root != NULL);
    assert(*(int*)tree->root->post.risk == 50);

    // Insertion 2 (Plus petit -> Gauche)
    insert(tree, p2, compareRisksInt);
    assert(tree->size == 2);
    assert(tree->root->left != NULL);
    assert(*(int*)tree->root->left->post.risk == 30);

    // Insertion 3 (Plus grand -> Droite)
    insert(tree, p3, compareRisksInt);
    assert(tree->size == 3);
    assert(tree->root->right != NULL);
    assert(*(int*)tree->root->right->post.risk == 70);

    // Nettoyage (Libération manuelle des risques, puis de l'arbre)
    freeMockRisk(p1);
    freeMockRisk(p2);
    freeMockRisk(p3);
    deleteTree(tree);

    printf("OK\n");
}

void test_search() {
    printf("[EN COURS] test_search... ");

    BST tree = createTree();
    Post p1 = createMockPost(1, 100);
    Post p2 = createMockPost(2, 50);
    Post p3 = createMockPost(3, 150);

    insert(tree, p1, compareRisksInt);
    insert(tree, p2, compareRisksInt);
    insert(tree, p3, compareRisksInt);

    // Test 1 : Élément présent
    int valToFind = 50;
    Post *found = search(tree, &valToFind, compareRisksInt);
    
    assert(found != NULL);          // Doit être trouvé
    assert(found->id == 2);         // L'ID doit correspondre
    assert(*(int*)found->risk == 50);

    // Test 2 : Élément absent
    int valNotPresent = 999;
    Post *notFound = search(tree, &valNotPresent, compareRisksInt);
    
    assert(notFound == NULL);       // Ne doit pas être trouvé

    // Nettoyage
    freeMockRisk(p1);
    freeMockRisk(p2);
    freeMockRisk(p3);
    deleteTree(tree);

    printf("OK\n");
}

void test_getMin_getMax() {
    printf("[EN COURS] test_getMin_getMax... ");

    BST tree = createTree();
    
    // Insertion dans le désordre : 50, 20, 80, 10, 90
    // Min attendu : 10
    // Max attendu : 90
    Post p1 = createMockPost(1, 50);
    Post p2 = createMockPost(2, 20);
    Post p3 = createMockPost(3, 80);
    Post p4 = createMockPost(4, 10);
    Post p5 = createMockPost(5, 90);

    insert(tree, p1, compareRisksInt);
    insert(tree, p2, compareRisksInt);
    insert(tree, p3, compareRisksInt);
    insert(tree, p4, compareRisksInt);
    insert(tree, p5, compareRisksInt);

    // Test Min
    Post *min = getMin(tree);
    assert(min != NULL);
    assert(*(int*)min->risk == 10);

    // Test Max
    Post *max = getMax(tree);
    assert(max != NULL);
    assert(*(int*)max->risk == 90);

    // Nettoyage
    freeMockRisk(p1); freeMockRisk(p2); freeMockRisk(p3); 
    freeMockRisk(p4); freeMockRisk(p5);
    deleteTree(tree);

    printf("OK\n");
}

void test_compare_functions() {
    printf("[EN COURS] test_compare_functions... ");

    // Test Int
    int a = 10, b = 20;
    assert(compareRisksInt(&a, &b) < 0);  // 10 - 20 = -10
    assert(compareRisksInt(&b, &a) > 0);  // 20 - 10 = 10
    assert(compareRisksInt(&a, &a) == 0); // 10 - 10 = 0

    // Test Double
    double x = 10.5, y = 20.5;
    assert(compareRisksDouble(&x, &y) < 0); // -1
    assert(compareRisksDouble(&y, &x) > 0); // 1
    assert(compareRisksDouble(&x, &x) == 0); // 0

    printf("OK\n");
}

// ==========================================
// 3. MAIN (LANCEUR)
// ==========================================

int main() {
    printf("======================================\n");
    printf("DEMARRAGE DE LA SUITE DE TESTS\n");
    printf("======================================\n");

    // Appel des fonctions de test
    test_createTree_and_isEmpty();
    test_compare_functions();
    test_insert_structure();
    test_search();
    test_getMin_getMax();

    printf("======================================\n");
    printf("TOUS LES TESTS ONT REUSSI !\n");
    printf("======================================\n");

    return 0;
}
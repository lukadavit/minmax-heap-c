#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "bst.h"

// --- UTILITAIRES ---

// Génère un Post avec allocation dynamique (simule la vraie utilisation)
Post createPerfPost(int id, int riskValue) {
    Post p;
    p.id = id;
    p.risk = malloc(sizeof(int));
    if (!p.risk) exit(1);
    *(int*)p.risk = riskValue;
    return p;
}

// Fonction pour libérer la mémoire spécifique au test
void freePerfPostRisks(BST tree) {
    // Note: Dans un vrai cas, il faudrait parcourir l'arbre pour free chaque risk.
    // Ici, pour le benchmark, on suppose que deleteTree libère la structure
    deleteTree(tree);
}

// --- MOTEUR DE TEST ---

void run_benchmark(int n_elements, int is_sorted) {
    printf("========================================\n");
    if (is_sorted) {
        printf("TEST: Insertion TRIEE (Worst Case) - N = %d\n", n_elements);
        printf("/!\\ Attention: Risque de Stack Overflow si N est trop grand\n");
    } else {
        printf("TEST: Insertion ALEATOIRE (Average Case) - N = %d\n", n_elements);
    }

    BST tree = createTree();
    clock_t start, end;
    double cpu_time_used;

    // ---------------------------------------------------------
    // 1. MESURE D'INSERTION
    // ---------------------------------------------------------
    printf("  -> [1/3] Insertion en cours...\n");
    
    start = clock();
    for (int i = 0; i < n_elements; i++) {
        int val;
        if (is_sorted) {
            val = i; // 0, 1, 2, 3... (Crée une ligne droite -> Liste chaînée)
        } else {
            val = rand() % (n_elements * 10); // Aléatoire
        }
        Post p = createPerfPost(i, val);
        insert(tree, p, compareRisksInt);
    }
    end = clock();
    
    cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;
    printf("     Temps Insertion: %f s (%.0f ops/sec)\n", 
           cpu_time_used, n_elements / (cpu_time_used > 0 ? cpu_time_used : 0.001));

    // ---------------------------------------------------------
    // 2. MESURE DE RECHERCHE
    // ---------------------------------------------------------
    printf("  -> [2/3] Recherche aléatoire (%d requetes)...\n", n_elements);
    
    start = clock();
    for (int i = 0; i < n_elements; i++) {
        int target = rand() % (n_elements * 10);
        search(tree, &target, compareRisksInt);
    }
    end = clock();

    cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;
    printf("     Temps Recherche: %f s\n", cpu_time_used);

    // ---------------------------------------------------------
    // 3. MESURE D'ACCÈS MIN / MAX
    // ---------------------------------------------------------
    // Comme c'est très rapide, on le fait N fois pour avoir un temps significatif
    printf("  -> [3/3] Acces répétitif Min & Max (%d fois chacun)...\n", n_elements);

    start = clock();
    for (int i = 0; i < n_elements; i++) {
        getMin(tree); // Doit descendre tout à gauche
        getMax(tree); // Doit descendre tout à droite
    }
    end = clock();

    cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;
    printf("     Temps Min/Max:   %f s\n", cpu_time_used);

    // Nettoyage
    deleteTree(tree);
    printf("========================================\n\n");
}

int main() {
    srand(time(NULL)); // Initialisation de l'aléatoire

    printf("DEMARRAGE DU BENCHMARK BST\n");
    printf("Note: Les temps incluent l'allocation memoire (malloc).\n\n");

    // --- TEST 1 : PETIT VOLUME ALEATOIRE ---
    run_benchmark(1000, 0); 

    // --- TEST 2 : MOYEN VOLUME ALEATOIRE ---
    run_benchmark(10000, 0); 

    // --- TEST 3 : GRAND VOLUME ALEATOIRE ---
    // C'est ici qu'on voit l'efficacité O(log n)
    // J'ai remis 100 000 car 1 000 000 prend parfois trop de RAM/Temps pour un simple test
    run_benchmark(100000, 0); 

    // --- TEST 4 : PIRE CAS (TRIÉ) ---
    // Ici, getMin sera instantané (racine), mais getMax devra tout parcourir (N)
    run_benchmark(5000, 1); 

    return 0;
}
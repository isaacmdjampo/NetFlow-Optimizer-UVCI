#include <stdio.h>
#include <stdlib.h>
#include "graphe.h"
#include "securite.h"

    int main() {
    printf("Test de l'Implementation du Graphe...\n");

    // 1. Créer un graphe avec 3 nœuds, non orienté (0)
    int nb_noeuds = 3;
    Graphe* g = creer_graphe(nb_noeuds, 0);
    if (g == NULL) {
        printf("Erreur : Echec de la creation du graphe.\n");
        return 1;
    }
    printf("Graphe cree avec succes (%d noeuds).\n", nb_noeuds);

    // 2. Ajouter des nœuds
    char* names[] = {"Routeur A", "Routeur B", "Routeur C"};
    for(int i=0; i<nb_noeuds; i++) {
        ajouter_noeud(g, i, names[i]);
    }
    printf("Noeuds initialises.\n");

    // 3. Ajouter des arêtes (src, dest, latence, bande passante, coût, sécurité)
    // A <-> B
    ajouter_arete(g, 0, 1, 10.5, 100.0, 5.0, 1); 
    // B <-> C
    ajouter_arete(g, 1, 2, 5.0, 1000.0, 2.0, 2); 
    printf("Aretes ajoutees.\n");

    // 4. Vérifier la matrice et la liste d'adjacence
    printf("\n--- Verification des Donnees ---\n");
    float val_0_1 = get_matrice_val(g, 0, 1);
    printf("Latence A-B (Verif Matrice) : %.2f (Attendu : 10.50)\n", val_0_1);

    Arete* adj_1 = get_aretes(g, 1);
    printf("Voisins du Noeud 1 (Routeur B) :\n");
    while(adj_1 != NULL) {
        printf(" - Vers Noeud %d (%s), Latence : %.2f\n", 
               adj_1->destination, names[adj_1->destination], adj_1->latence);
        adj_1 = adj_1->suivant;
    }


    // 5. Tester le module de sécurité (Graphe non orienté)
    printf("\n--- Test Module Securite (Non oriente) ---\n");
    trouver_points_articulation(g);
    trouver_ponts(g);

    // Créer un cycle : 0 (A) - 2 (C)
    printf("Ajout arete A-C pour creer un cycle...\n");
    ajouter_arete(g, 0, 2, 8.0, 500.0, 3.0, 1);
    if (detecter_cycle(g)) {
        printf("Cycle detecte (Attendu : Oui)\n");
    } else {
        printf("Aucun cycle detecte (Inattendu)\n");
    }

    // 6. Tester le module de sécurité (Graphe orienté pour CFC)
    printf("\n--- Test Module Securite (Oriente : CFC) ---\n");
    // Créer un nouveau graphe orienté

    Graphe* g_dir = creer_graphe(5, 1); // 5 nodes, directed
    if (g_dir != NULL) {
        for(int i=0; i<5; i++) {
            char tmpName[20];
            sprintf(tmpName, "Node %d", i);
            ajouter_noeud(g_dir, i, tmpName);
        }
        // Créer des CFC : 0->1->2->0 et 3->4->3
        ajouter_arete(g_dir, 0, 1, 1, 1, 1, 1);
        ajouter_arete(g_dir, 1, 2, 1, 1, 1, 1);
        ajouter_arete(g_dir, 2, 0, 1, 1, 1, 1);
        ajouter_arete(g_dir, 2, 3, 1, 1, 1, 1); // Lien entre les composants
        ajouter_arete(g_dir, 3, 4, 1, 1, 1, 1);
        ajouter_arete(g_dir, 4, 3, 1, 1, 1, 1);

        tarjan_scc(g_dir);
        
        if (detecter_cycle(g_dir)) {
            printf("Cycle detecte dans graphe oriente (Attendu : Oui)\n");
        }

        liberer_graphe(g_dir);
    }

    // 7. Nettoyage
    liberer_graphe(g);
    printf("\nGraphe libere. Test termine.\n");

    return 0;
}

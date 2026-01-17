/* =========================
   securite.c
   Compatible avec :
   - get_nb_noeuds(Graphe*)
   - get_aretes(Graphe*, int)
   - Arete { destination, suivant, ... }
   Et (optionnel mais recommandé) Graphe { int oriente; }
   ========================= */

#include <stdio.h>
#include <stdlib.h>
#include "securite.h"

/* ============================================================
   1) DETECTION DE CYCLE
   - Orienté : DFS avec 3 couleurs (0=blanc,1=gris,2=noir)
   - Non orienté : DFS avec parent
   ============================================================ */

static int dfs_cycle_oriente(Graphe* g, int u, int* couleur) {
    couleur[u] = 1; // gris (dans la pile de récursion)

    for (Arete* a = get_aretes(g, u); a != NULL; a = a->suivant) {
        int v = a->destination;

        if (couleur[v] == 1) {
            // retour vers un noeud gris => cycle
            return 1;
        }
        if (couleur[v] == 0) {
            if (dfs_cycle_oriente(g, v, couleur)) return 1;
        }
    }

    couleur[u] = 2; // noir (terminé)
    return 0;
}

static int dfs_cycle_non_oriente(Graphe* g, int u, int parent, int* visited) {
    visited[u] = 1;

    for (Arete* a = get_aretes(g, u); a != NULL; a = a->suivant) {
        int v = a->destination;

        if (!visited[v]) {
            if (dfs_cycle_non_oriente(g, v, u, visited)) return 1;
        } else if (v != parent) {
            // voisin déjà visité et différent du parent => cycle
            return 1;
        }
    }

    return 0;
}

int detecter_cycle(Graphe* g) {
    if (!g) return 0;

    int N = get_nb_noeuds(g);
    if (N <= 0) return 0;

    // Si le champ oriente n'est pas accessible, mets cette ligne à 1 ou 0 selon votre choix
    int oriente = g->oriente;

    if (oriente) {
        int* couleur = (int*)calloc(N, sizeof(int));
        if (!couleur) return 0;

        for (int i = 0; i < N; i++) {
            if (couleur[i] == 0) {
                if (dfs_cycle_oriente(g, i, couleur)) {
                    free(couleur);
                    return 1;
                }
            }
        }
        free(couleur);
        return 0;
    } else {
        int* visited = (int*)calloc(N, sizeof(int));
        if (!visited) return 0;

        for (int i = 0; i < N; i++) {
            if (!visited[i]) {
                if (dfs_cycle_non_oriente(g, i, -1, visited)) {
                    free(visited);
                    return 1;
                }
            }
        }
        free(visited);
        return 0;
    }
}

/* ============================================================
   2) TARJAN SCC (Composantes fortement connexes)
   - Très utile si graphe orienté
   - Complexité O(V+E)
   ============================================================ */

static void tarjan_dfs(Graphe* g, int u,
                       int* index, int* low, int* onStack,
                       int* stack, int* top,
                       int* currentIndex) {

    index[u] = *currentIndex;
    low[u] = *currentIndex;
    (*currentIndex)++;

    stack[(*top)++] = u;
    onStack[u] = 1;

    for (Arete* a = get_aretes(g, u); a != NULL; a = a->suivant) {
        int v = a->destination;

        if (index[v] == -1) {
            tarjan_dfs(g, v, index, low, onStack, stack, top, currentIndex);
            if (low[v] < low[u]) low[u] = low[v];
        } else if (onStack[v]) {
            if (index[v] < low[u]) low[u] = index[v];
        }
    }

    // Racine d'une SCC
    if (low[u] == index[u]) {
        printf("CFC (Composantes Fortement Connexes) : ");
        while (*top > 0) {
            int w = stack[--(*top)];
            onStack[w] = 0;
            printf("%d ", w);
            if (w == u) break;
        }
        printf("\n");
    }
}

void tarjan_scc(Graphe* g) {
    if (!g) return;

    int N = get_nb_noeuds(g);
    if (N <= 0) return;

    int* index = (int*)malloc(N * sizeof(int));
    int* low = (int*)malloc(N * sizeof(int));
    int* onStack = (int*)calloc(N, sizeof(int));
    int* stack = (int*)malloc(N * sizeof(int));

    if (!index || !low || !onStack || !stack) {
        free(index); free(low); free(onStack); free(stack);
        return;
    }

    for (int i = 0; i < N; i++) {
        index[i] = -1;
        low[i] = -1;
    }

    int top = 0;
    int currentIndex = 0;

    for (int i = 0; i < N; i++) {
        if (index[i] == -1) {
            tarjan_dfs(g, i, index, low, onStack, stack, &top, &currentIndex);
        }
    }

    free(index);
    free(low);
    free(onStack);
    free(stack);
}

/* ============================================================
   3) POINTS D'ARTICULATION (graphes non orientés)
   4) PONTS (bridges) (graphes non orientés)
   - DFS low-link
   - Complexité O(V+E)
   ============================================================ */

static void dfs_articulation_bridges(Graphe* g, int u, int parent,
                                     int* visited, int* disc, int* low,
                                     int* time,
                                     int* isArticulation,
                                     int printBridges) {
    visited[u] = 1;
    disc[u] = low[u] = (*time)++;
    int children = 0;

    for (Arete* a = get_aretes(g, u); a != NULL; a = a->suivant) {
        int v = a->destination;

        if (!visited[v]) {
            children++;
            dfs_articulation_bridges(g, v, u, visited, disc, low, time,
                                     isArticulation, printBridges);

            if (low[v] < low[u]) low[u] = low[v];

            // Point d'articulation :
            // 1) racine avec >=2 enfants
            // 2) non-racine et low[v] >= disc[u]
            if (parent == -1 && children >= 2) {
                isArticulation[u] = 1;
            }
            if (parent != -1 && low[v] >= disc[u]) {
                isArticulation[u] = 1;
            }

            // Pont : low[v] > disc[u]
            if (printBridges && low[v] > disc[u]) {
                printf("Pont : %d - %d\n", u, v);
            }

        } else if (v != parent) {
            // Arête de retour
            if (disc[v] < low[u]) low[u] = disc[v];
        }
    }
}

void trouver_points_articulation(Graphe* g) {
    if (!g) return;

    int oriente = g->oriente;
    if (oriente) {
        printf("[Info] Points d'articulation : typiquement pour graphe NON oriente.\n");
        printf("       Votre graphe est oriente -> ignore ou adaptez la definition.\n");
        return;
    }

    int N = get_nb_noeuds(g);
    int* visited = (int*)calloc(N, sizeof(int));
    int* disc = (int*)malloc(N * sizeof(int));
    int* low = (int*)malloc(N * sizeof(int));
    int* isArt = (int*)calloc(N, sizeof(int));

    if (!visited || !disc || !low || !isArt) {
        free(visited); free(disc); free(low); free(isArt);
        return;
    }

    int time = 0;
    for (int i = 0; i < N; i++) {
        if (!visited[i]) {
            dfs_articulation_bridges(g, i, -1, visited, disc, low, &time, isArt, 0);
        }
    }

    printf("Points d'articulation : ");
    int found = 0;
    for (int i = 0; i < N; i++) {
        if (isArt[i]) {
            printf("%d ", i);
            found = 1;
        }
    }
    if (!found) printf("(aucun)");
    printf("\n");

    free(visited); free(disc); free(low); free(isArt);
}

void trouver_ponts(Graphe* g) {
    if (!g) return;

    int oriente = g->oriente;
    if (oriente) {
        printf("[Info] Ponts : typiquement pour graphe NON oriente.\n");
        printf("       Votre graphe est oriente -> ignore ou adaptez la definition.\n");
        return;
    }

    int N = get_nb_noeuds(g);
    int* visited = (int*)calloc(N, sizeof(int));
    int* disc = (int*)malloc(N * sizeof(int));
    int* low = (int*)malloc(N * sizeof(int));
    int* isArt = (int*)calloc(N, sizeof(int)); // pas utilisé ici, mais réutilise la même DFS

    if (!visited || !disc || !low || !isArt) {
        free(visited); free(disc); free(low); free(isArt);
        return;
    }

    int time = 0;
    for (int i = 0; i < N; i++) {
        if (!visited[i]) {
            dfs_articulation_bridges(g, i, -1, visited, disc, low, &time, isArt, 1);
        }
    }

    free(visited); free(disc); free(low); free(isArt);
}

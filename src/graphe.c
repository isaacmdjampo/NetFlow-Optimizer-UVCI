#include "graphe.h"
#include <string.h>

/* Valeur représentant l'absence de liaison */
#define INF 1e9

/* =======================================================
   FONCTION : creer_graphe
   -------------------------------------------------------
   Rôle :
   - Allouer la mémoire du graphe
   - Initialiser les nœuds
   - Initialiser la matrice d’adjacence
   ======================================================= */
Graphe* creer_graphe(int nb_noeuds, int oriente) {
    int i, j;

    /* Allocation du graphe */
    Graphe* g = (Graphe*)malloc(sizeof(Graphe));
    if (g == NULL) {
        return NULL;
    }

    g->nb_noeuds = nb_noeuds;
    g->oriente = oriente;

    /* Allocation du tableau de nœuds */
    g->noeuds = (Noeud*)malloc(nb_noeuds * sizeof(Noeud));
    if (g->noeuds == NULL) {
        free(g);
        return NULL;
    }

    /* Initialisation des nœuds */
    for (i = 0; i < nb_noeuds; i++) {
        g->noeuds[i].id = i;
        strcpy(g->noeuds[i].nom, "");
        g->noeuds[i].aretes = NULL;
    }

    /* Allocation de la matrice d’adjacence */
    g->matrice_adj = (float**)malloc(nb_noeuds * sizeof(float*));
    if (g->matrice_adj == NULL) {
        free(g->noeuds);
        free(g);
        return NULL;
    }

    for (i = 0; i < nb_noeuds; i++) {
        g->matrice_adj[i] = (float*)malloc(nb_noeuds * sizeof(float));
        for (j = 0; j < nb_noeuds; j++) {
            /* INF signifie : pas de liaison */
            g->matrice_adj[i][j] = INF;
        }
    }

    return g;
}



//    -------------------------------------------------------
//    Rôle :
//    - Donner un nom à un nœud existant
//    Remarque :
//    - Les nœuds sont déjà créés dans creer_graphe
//    ======================================================= */
void ajouter_noeud(Graphe* g, int id, const char* nom) {
    if (g == NULL || id < 0 || id >= g->nb_noeuds) {
        return;
    }

    strcpy(g->noeuds[id].nom, nom);
}



/* =======================================================
   FONCTION : ajouter_arete
   -------------------------------------------------------
   Rôle :
   - Ajouter une liaison entre deux nœuds
   - Mettre à jour :
       * la liste d’adjacence
       * la matrice d’adjacence
   ======================================================= */
void ajouter_arete(Graphe* g,
                   int src,
                   int dest,
                   float latence,
                   float bande_passante,
                   float cout,
                   int securite) {

    if (g == NULL || src < 0 || dest < 0 ||
        src >= g->nb_noeuds || dest >= g->nb_noeuds) {
        return;
    }

    /* Création de l’arête src -> dest */
    Arete* a = (Arete*)malloc(sizeof(Arete));
    if (a == NULL) {
        return;
    }

    a->destination = dest;
    a->latence = latence;
    a->bande_passante = bande_passante;
    a->cout = cout;
    a->securite = securite;

    /* Insertion en tête de la liste d’adjacence */
    a->suivant = g->noeuds[src].aretes;
    g->noeuds[src].aretes = a;

    /* Mise à jour de la matrice d’adjacence */
    g->matrice_adj[src][dest] = latence;

    /* Si le graphe n’est pas orienté, on ajoute l’arête inverse */
    if (!g->oriente) {
        Arete* b = (Arete*)malloc(sizeof(Arete));
        if (b == NULL) {
            return;
        }

        b->destination = src;
        b->latence = latence;
        b->bande_passante = bande_passante;
        b->cout = cout;
        b->securite = securite;

        b->suivant = g->noeuds[dest].aretes;
        g->noeuds[dest].aretes = b;

        g->matrice_adj[dest][src] = latence;
    }
}



/* =======================================================
   FONCTION : get_nb_noeuds
   -------------------------------------------------------
   Rôle :
   - Retourner le nombre total de nœuds
   ======================================================= */
int get_nb_noeuds(Graphe* g) {
    if (g == NULL) {
        return 0;
    }
    return g->nb_noeuds;
}


/* =======================================================
   FONCTION : get_aretes
   -------------------------------------------------------
   Rôle :
   - Retourner la liste d’adjacence d’un nœud
   - Utilisée par les algorithmes
   ======================================================= */
Arete* get_aretes(Graphe* g, int id_noeud) {
    if (g == NULL || id_noeud < 0 || id_noeud >= g->nb_noeuds) {
        return NULL;
    }
    return g->noeuds[id_noeud].aretes;
}


/* =======================================================
   FONCTION : get_matrice_val
   -------------------------------------------------------
   Rôle :
   - Retourner la valeur de la matrice d’adjacence
   ======================================================= */
float get_matrice_val(Graphe* g, int i, int j) {
    if (g == NULL || i < 0 || j < 0 ||
        i >= g->nb_noeuds || j >= g->nb_noeuds) {
        return INF;
    }
    return g->matrice_adj[i][j];
}


/* =======================================================
   FONCTION : liberer_graphe
   -------------------------------------------------------
   Rôle :
   - Libérer toute la mémoire du graphe
   - Éviter les fuites mémoire
   ======================================================= */
void liberer_graphe(Graphe* g) {
    int i;

    if (g == NULL) {
        return;
    }

    /* Libération des listes d’arêtes */
    for (i = 0; i < g->nb_noeuds; i++) {
        Arete* a = g->noeuds[i].aretes;
        while (a != NULL) {
            Arete* temp = a;
            a = a->suivant;
            free(temp);
        }
    }

    /* Libération de la matrice d’adjacence */
    for (i = 0; i < g->nb_noeuds; i++) {
        free(g->matrice_adj[i]);
    }
    free(g->matrice_adj);

    /* Libération des nœuds */
    free(g->noeuds);

    /* Libération du graphe */
    free(g);
}
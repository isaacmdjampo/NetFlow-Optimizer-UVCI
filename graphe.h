#ifndef GRAPHE_H
#define GRAPHE_H

/*
=========================================================
 Module : Graphe
 Rôle   : Définir la structure de base du réseau
 Auteur : Groupe Projet Algo
---------------------------------------------------------
 Ce fichier définit :
  - les structures de données (Graphe, Noeud, Arete)
  - les fonctions de base pour manipuler le graphe

 IMPORTANT :
  - Ce fichier est une INTERFACE (contrat)
  - Il ne contient PAS l'implémentation
  - Les autres modules doivent utiliser UNIQUEMENT
    les fonctions déclarées ici
=========================================================
*/

#include <stdio.h>
#include <stdlib.h>

/* =======================================================
   STRUCTURE : Arete
   -------------------------------------------------------
   Représente une liaison entre deux nœuds du réseau
   Cette structure permet de construire la liste
   d’adjacence (liste chaînée d’arêtes)
   ======================================================= */
typedef struct Arete {
    int destination;          // Identifiant du nœud destination

    /* Poids de l’arête (selon le projet) */
    float latence;            // Temps de transmission
    float bande_passante;     // Bande passante du lien
    float cout;               // Coût de la liaison
    int securite;             // Niveau de sécurité

    struct Arete* suivant;    // Pointeur vers l’arête suivante
} Arete;


/* =======================================================
   STRUCTURE : Noeud
   -------------------------------------------------------
   Représente un équipement du réseau :
   serveur, routeur, ordinateur, etc.
   ======================================================= */
typedef struct Noeud {
    int id;                   // Identifiant unique du nœud
    char nom[50];             // Nom du nœud (optionnel mais utile)

    /* Liste des arêtes sortantes :
       -> correspond à la liste d’adjacence du nœud */
    Arete* aretes;
} Noeud;


/* =======================================================
   STRUCTURE : Graphe
   -------------------------------------------------------
   Représente le réseau complet
   Il centralise toutes les informations
   ======================================================= */
typedef struct Graphe {
    int nb_noeuds;             // Nombre total de nœuds du graphe

    /* Tableau de nœuds */
    Noeud* noeuds;

    /* Matrice d’adjacence :
       - matrice[i][j] contient un poids ou une valeur spéciale
       - permet une vision globale du réseau */
    float** matrice_adj;

    /* Indique si le graphe est orienté ou non
       1 = orienté
       0 = non orienté */
    int oriente;
} Graphe;


/* =======================================================
   FONCTIONS DE BASE DU GRAPHE
   ======================================================= */

/* Création et destruction */
Graphe* creer_graphe(int nb_noeuds, int oriente);
void liberer_graphe(Graphe* g);


/* Construction du graphe */
void ajouter_noeud(Graphe* g, int id, const char* nom);

void ajouter_arete(Graphe* g,
                   int src,
                   int dest,
                   float latence,
                   float bande_passante,
                   float cout,
                   int securite);


/* Fonctions d’accès (utilisées par les algorithmes) */
int get_nb_noeuds(Graphe* g);

/* Retourne la liste d’arêtes (liste d’adjacence)
   du nœud dont l’identifiant est id_noeud */
Arete* get_aretes(Graphe* g, int id_noeud);

/* Retourne la valeur de la matrice d’adjacence */
float get_matrice_val(Graphe* g, int i, int j);

#endif /* GRAPHE_H */

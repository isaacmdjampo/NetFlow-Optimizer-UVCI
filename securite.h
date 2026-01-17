/* =========================
   securite.h
   ========================= */
#ifndef SECURITE_H
#define SECURITE_H

#include "graphe.h"

/* --------- Cycles ---------
   Retourne 1 si un cycle existe, 0 sinon.
*/
int detecter_cycle(Graphe* g);

/* --------- SCC (Tarjan) ---------
   Affiche les SCC sur stdout.
   (Tu peux adapter pour stocker les SCC au lieu d'afficher.)
*/
void tarjan_scc(Graphe* g);

/* --------- Points d'articulation ---------
   Uniquement pertinent si graphe non orienté.
   Affiche les points d'articulation.
*/
void trouver_points_articulation(Graphe* g);

/* --------- Ponts (bridges) ---------
   Uniquement pertinent si graphe non orienté.
   Affiche les ponts (u - v).
*/
void trouver_ponts(Graphe* g);

#endif

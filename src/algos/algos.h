#ifndef ALGOS_H
#define ALGOS_H

#include "structures.h"
#define DENSITE 5
#define MAX_POIDS 9

void BFS(int m_adj[N][N], int origine, noeud* n);
void dijkstra(int m_adj[N][N], int origine, noeud *n);
int *A_etoile_chemin(int m_adj[N][N], int depart, int arrivee, int *taille_chemin);

#endif

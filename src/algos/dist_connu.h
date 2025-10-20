#ifndef DIST_CONNU_H
#define DIST_CONNU_H
#define SDL_MAIN_HANDLED
#include "algos.h"
#include <limits.h>
#include "../utils/utils.h"
#include "structures.h"
#include "../utils/constantes.h"
#include "partition_avec_arete.h"

void construire_matrice_adjacence(int murs[N_LABY][N_LABY], int m_adj[N][N]);
int generation_grille_vide2(arete G[]);
void generation_matrice_graphe(int G[N][N], arete graphe[], int n);
int chercher_min(int labyrinthe[N][N], int grille[N][N], noeud *n,
                 int noeud_actuel);
void algo_destination_connu(int labyrinthe[N][N], int origine, int destination,file *F);
int charger_murs(const char *fichier, int murs[N_LABY][N_LABY]);
void supprimer_de_file(file *f, int valeur);
void DFS_a(int m_adj[N][N], int origine, int destination, file *F);
void afficher_file(file *F);
#endif
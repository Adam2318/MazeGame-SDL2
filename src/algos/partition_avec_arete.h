#ifndef PARTITION_AVEC_ARETE_H
#define PARTITION_AVEC_ARETE_H
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <SDL2/SDL.h>
#include "../utils/constantes.h"

#define MAX_EDGES (2 * N_LABY * (N_LABY - 1)) 

typedef struct {
    int u, v;
} arete;

typedef struct {
    int parent[N];
    int hauteur[N];
} partition;

void generer_graphe(arete graphe[], int *edge_count);
void init_partition(partition* p);
int trouver_classe(partition* p, int i);
int fusion(partition* p, int i, int j);
void fisher_yates(arete G[], int n);
int generation_grille_vide(arete G[]);
void afficher_partition(partition *p, int compression);
void partitionner(partition *p, arete graphe[], int edge_count, arete arbre[], int *tree_count);
void construire_arbre_couvrant(arete G[], int edge_count, arete arbre[], int* tree_count);
void generer_dot(arete graphe[], int edge_count, arete arbre[], int tree_count);
void index_to_coord(int index, int* x, int* y);
void supprimer_mur(int murs[N_LABY][N_LABY], int u, int v);
void dessiner_murs(SDL_Renderer* renderer, int x, int y, int murs[N_LABY][N_LABY]);
void afficher_terminal(int murs[N_LABY][N_LABY]);

#endif

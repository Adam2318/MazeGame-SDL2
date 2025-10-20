#include "algos.h"
#include <SDL2/SDL.h>
#include <limits.h>
#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include "dist_connu.h"

#define MAX_EDGES (2 * N_LABY * (N_LABY - 1))



void supprimer_de_file(file *f, int valeur) {
    int i = f->tete;
    while (i != f->queue) {
        if (f->tab[i] == valeur) {
            for (int j = i; j != (f->queue - 1 + TAILLE) % TAILLE; j = (j + 1) % TAILLE)
                f->tab[j] = f->tab[(j + 1) % TAILLE];
            f->queue = (f->queue - 1 + TAILLE) % TAILLE;
            return;
        }
        i = (i + 1) % TAILLE;
    }
}

void DFS_a(int m_adj[N][N], int origine, int destination, file *F) {
    int G[N][N] = {0}; 
    int noeuds_visites[N] = {0};
    file *O = malloc(sizeof(file));
    initialiser_file(O);
    
   
    enfiler(O, origine);
    int current_node = origine; 
    
    while (current_node != destination) {
        enfiler(F, current_node);
        noeuds_visites[current_node] = 1;
        supprimer_de_file(O, current_node);
        
      
        int next_node = -1;
        for (int i = 0; i < N; i++) {
            if (m_adj[current_node][i] && !noeuds_visites[i]) {
                G[current_node][i] = 1;
                G[i][current_node] = 1;
                
                if (!existe(O, i)) {
                    enfiler(O, i);
                }
                
                if (next_node == -1) {
                    next_node = i;
                }
            }
        }
        
        if (next_node == -1) {
            if (filevide(O)) {
                //printf("Aucun chemin possible!\n");
                break;
            }
            
            noeud *n = malloc(sizeof(noeud));
            dijkstra(G, current_node, n);
            
            int min_dist = INT_MAX;
            for (int i = O->tete; i < O->queue; i++) {
                int candidat = O->tab[i];
                if (n->distance[candidat] < min_dist) {
                    next_node = candidat;
                    min_dist = n->distance[candidat];
                }
            }
            free(n);
            
            int TAILLE_chemin = 0;
            int *chemin = A_etoile_chemin(G, current_node, next_node, &TAILLE_chemin);
            if (chemin && TAILLE_chemin > 1) {
                for (int i = 1; i < TAILLE_chemin-1; i++) {
                    current_node = chemin[i];
                    enfiler(F, current_node);
                    noeuds_visites[current_node] = 1;
                  
                }
                free(chemin);
                continue;
            }
        }
        
        current_node = next_node;
    }
    
    free(O);
}


void afficher_file(file *F) {
    if (filevide(F)) {
        printf("File vide\n");
        return;
    }

    printf("Chemin : ");
    for (int i = F->tete; i != F->queue; i = (i + 1) % TAILLE) {
        printf("-> %d ", F->tab[i]);
    }
    printf("\n");
}
/*
int main() {
    srand(time(NULL));

    int murs[N_LABY][N_LABY];
    int labyrinthe[N][N];

    if (!charger_murs("murs.dat", murs)) {
        printf("Erreur de chargement du fichier murs.dat\n");
        return 1;
    }

    construire_matrice_adjacence(murs, labyrinthe);

    file *F = malloc(sizeof(file));
    initialiser_file(F);

    int origine = 0;
    int destination;
    do {
        destination = rand() % N;
    } while (destination == origine);

    DFS_a(labyrinthe, origine, destination, F);
    printf("--------------------------\n");
    afficher_file(F);

    free(F);
    return 0;
}*/
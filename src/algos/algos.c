#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <math.h>
#include <time.h>
#include "structures.h"


/**********************************************
                    BFS
***********************************************/
void BFS(int m_adj[N][N], int origine,noeud* n){
    file * f = malloc(sizeof(file));
    initialiser_file(f);
    initialiser_noeuds(n ,origine);
    n->visite[origine]=1;
    enfiler(f,origine);
    while(!filevide(f)){
        int x=defiler(f);
        for(int k=0;k<N;++k){
            if(n->visite[k]==0 && m_adj[x][k]==1){
                enfiler(f,k);
                n->visite[k]=1;
                n->distance[k]=n->distance[x]+1;
            }
        }
    }
    free(f);
}

/**********************************************
                DIJKSTRA    
***********************************************/
void dijkstra(int m_adj[N][N], int origine, noeud *n) {
    tas t;
    t.taille = 0;
    initialiser_noeuds(n,origine);
    inserer(&t, origine, n);
    while (t.taille > 0) {
        int u = extraire_min(&t, n);
        if (n->visite[u]) continue;
        n->visite[u] = 1;

        for (int v = 0; v < N; v++) {
            if (m_adj[u][v] > 0 && !n->visite[v]) {
                int alt = n->distance[u] + m_adj[u][v];
                if (alt < n->distance[v]) {
                    n->distance[v] = alt;
                    inserer(&t, v, n);
                }
            }
        }
    }
}
/**********************************************
                A_etoile 
***********************************************/
int *A_etoile_chemin(int m_adj[N][N], int depart, int arrivee, int *taille_chemin) {
    int g[N], parent[N];
    bool ferme[N] = {false};
    int positions[N][2];
    initialiser_positions(positions);

    for (int i = 0; i < N; i++) {
        g[i] = INF;
        parent[i] = -1;
    }
    g[depart] = 0;

    tas_prioritaire ouvert;
    initialiser_tas_prioritaire(&ouvert);

    int h = estimation(positions[depart][0], positions[arrivee][0],
                       positions[depart][1], positions[arrivee][1], 1);
    inserer_tas_prioritaire(&ouvert, depart, g[depart] + h);

    while (ouvert.taille > 0) {
        int u = extraire_min_tas_prioritaire(&ouvert);

        if (u == arrivee) {
            if (parent[u] == -1 && u != depart) {
                *taille_chemin = 0;
                return NULL;
            }
            int compteur = 0, temp = u;
            while (temp != -1) {
                compteur++;
                temp = parent[temp];
            }

            *taille_chemin = compteur;
            int *chemin = malloc(compteur * sizeof(int));
            if (!chemin) {
                printf("Erreur d’allocation memoire pour le chemin.\n");
                *taille_chemin = 0;
                return NULL;
            }
            temp = u;
            for (int i = compteur - 1; i >= 0; i--) {
                chemin[i] = temp;
                temp = parent[temp];
            }
            return chemin;
        }

        if (ferme[u])
            continue;
        ferme[u] = true;

        for (int v = 0; v < N; v++) {
            if (m_adj[u][v] > 0 && !ferme[v]) {
                int tentative_g = g[u] + m_adj[u][v];
                if (tentative_g < g[v]) {
                    g[v] = tentative_g;
                    parent[v] = u;

                    int h = estimation(positions[v][0], positions[arrivee][0],
                                       positions[v][1], positions[arrivee][1], 1);
                    inserer_tas_prioritaire(&ouvert, v, g[v] + h);
                }
            }
        }
    }

    *taille_chemin = 0;
    return NULL;
}

/*
int main() {
int m_adj[N][N]={0};
srand(time(NULL));
for (int i = 0; i < N; ++i) {
    int arcs = rand() % (DENSITE + 1); // 0 à DENSITE arcs sortants
    for (int k = 0; k < arcs; ++k) {
        int j = rand() % N;
        while (j == i || m_adj[i][j] != 0) {
            j = rand() % N;
        }
        m_adj[i][j] = 1 + rand() % MAX_POIDS;
    }
}
int taille;
    for(int h=0;h<N;++h){ 
        printf("iteration : %d\n",h);
        int* chemin=NULL;
        chemin = A_etoile_chemin(m_adj, h,N, &taille);
if (chemin != NULL) {
    for (int i = 0; i < taille; i++) {
        printf("%d ", chemin[i]);
    }
    free(chemin);
} else {
    printf("Aucun chemin trouve.\n");
}
printf("\n");
    }
    return 0;
}
 */
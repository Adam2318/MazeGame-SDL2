#include "dist_connu.h"

#define MAX_EDGES (2 * N_LABY * (N_LABY - 1))

void construire_matrice_adjacence(int murs[N_LABY][N_LABY], int m_adj[N][N]) {
  for (int i = 0; i < N; i++)
    for (int j = 0; j < N; j++)
      m_adj[i][j] = 0;

  for (int y = 0; y < N_LABY; y++) {
    for (int x = 0; x < N_LABY; x++) {
      int index = y * N_LABY + x;

      if (!(murs[y][x] & 1) && y > 0) {
        int voisin = (y - 1) * N_LABY + x;
        m_adj[index][voisin] = 1;
        m_adj[voisin][index] = 1;
      }
      if (!(murs[y][x] & 2) && x < N_LABY - 1) {
        int voisin = y * N_LABY + (x + 1);
        m_adj[index][voisin] = 1;
        m_adj[voisin][index] = 1;
      }
      if (!(murs[y][x] & 4) && y < N_LABY - 1) {
        int voisin = (y + 1) * N_LABY + x;
        m_adj[index][voisin] = 1;
        m_adj[voisin][index] = 1;
      }
      if (!(murs[y][x] & 8) && x > 0) {
        int voisin = y * N_LABY + (x - 1);
        m_adj[index][voisin] = 1;
        m_adj[voisin][index] = 1;
      }
    }
  }
}

/*******************************************/
int generation_grille_vide2(arete G[]) {
  int edge_count = 0;
  for (int x = 0; x < N_LABY; x++) {
    for (int y = 0; y < N_LABY; y++) {
      int i = x * N_LABY + y;

      if (x + 1 < N_LABY) {
        G[edge_count++] = (arete){i, (x + 1) * N_LABY + y};
      }
      if (y + 1 < N_LABY) {
        G[edge_count++] = (arete){i, x * N_LABY + (y + 1)};
      }
    }
  }
  return edge_count;
}

void generation_matrice_graphe(int G[N][N], arete graphe[], int n) {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      G[i][j] = 0;
    }
  }

  for (int i = 0; i < n; i++) {
    int u = graphe[i].u;
    int v = graphe[i].v;
    G[u][v] = 1;
    G[v][u] = 1;
  }
}

int chercher_min(int labyrinthe[N][N], int grille[N][N], noeud *n,
                 int noeud_actuel) {
  int min = INT_MAX;
  int suiv = noeud_actuel;

  for (int i = 0; i < N; i++) {
    if (grille[i][noeud_actuel]) {
      if (!labyrinthe[i][noeud_actuel]) {
        grille[i][noeud_actuel] = 0;
      } else {
        if (n->distance[i] < min) {
          min = n->distance[i];
          suiv = i;
        }
      }
    }
  }

  return suiv;
}

void algo_destination_connu(int labyrinthe[N][N], int origine, int destination,
                            file *F) {
  int grille[N][N];
  arete G[MAX_EDGES];
  int edge_count = generation_grille_vide2(G);
  generation_matrice_graphe(grille, G, edge_count);

  initialiser_file(F);
  noeud *n = malloc(sizeof(noeud));
  if (n == NULL) {
    fprintf(stderr, "Erreur d'allocation de memoire\n");
    exit(EXIT_FAILURE);
  }

  dijkstra(grille, destination, n);

  while (origine != destination) {
    int suiv = chercher_min(labyrinthe, grille, n, origine);
    if (n->distance[suiv] > n->distance[origine]) {
      dijkstra(grille, destination, n);
    } else {
      enfiler(F, origine);
      origine = suiv;
    }
  }
  enfiler(F, destination);
}

/*********************************************************************/
/*
int main(int argc, char *argv[]) {
  printf("debut\n");

  int murs[N_LABY][N_LABY];
  int labyrinthe[N][N]; 
  
  charger_murs("murs.dat", murs);
  construire_matrice_adjacence(murs, labyrinthe);

  file F;
  int origine = 0;
  int destination =399;
  algo_destination_connu(labyrinthe, origine, destination, &F, murs);

  while(F.tete!=F.queue){
    int x=defiler(&F);
    printf("%d ->",x);
  }
  return 0;
}

*/

#include "utils.h"
#include "../algos/partition_avec_arete.h"

void index_to_coord(int index, int *x, int *y) {
  *x = index % N_LABY;
  *y = index / N_LABY;
}

int coord_to_index(int x, int y) { return N_LABY * y + x; }

void supprimer_mur(int murs[N_LABY][N_LABY], int u, int v) {
  int x1, y1, x2, y2;
  index_to_coord(u, &x1, &y1);
  index_to_coord(v, &x2, &y2);

  int dx = x2 - x1;
  int dy = y2 - y1;

  if (dx == 1) {
    murs[y1][x1] -= 2;
    murs[y2][x2] -= 8;
  } else if (dx == -1) {
    murs[y1][x1] -= 8;
    murs[y2][x2] -= 2;
  } else if (dy == 1) {
    murs[y1][x1] -= 4;
    murs[y2][x2] -= 1;
  } else if (dy == -1) {
    murs[y1][x1] -= 1;
    murs[y2][x2] -= 4;
  }
}


bool verfif_collision(SDL_Rect a, SDL_Rect b) {
  return (a.x < b.x + b.w && a.x + a.w > b.x && a.y < b.y + b.h &&
          a.y + a.h > b.y);
}

void sauvegarder_murs(const char *filename, int murs[N_LABY][N_LABY]) {
  FILE *f = fopen(filename, "wb");
  if (!f) {
    perror("Erreur ouverture fichier sauvegarde");
    return;
  }
  fwrite(murs, sizeof(int), N_LABY * N_LABY, f);
  fclose(f);
}

int charger_murs(const char *fichier, int murs[N_LABY][N_LABY]) {
  FILE *f = fopen(fichier, "rb");
  if (!f)
    return 0;
  fread(murs, sizeof(int), N_LABY * N_LABY, f);
  fclose(f);
  return 1;
}


void preparer_murs(int murs[N_LABY][N_LABY]) {
  printf(
      "Fichier murs.dat non trouvé. Génération d’un nouveau labyrinthe...\n");
  arete graphe[MAX_EDGES], arbre[MAX_EDGES];
  int edge_count, tree_count;
  printf("1\n");
  edge_count = generation_grille_vide(graphe);
  printf("2\n");
  fisher_yates(graphe, edge_count);
  printf("3\n");
  construire_arbre_couvrant(graphe, edge_count, arbre, &tree_count);
  printf("matrice genere");

  for (int y = 0; y < N_LABY; y++)
    for (int x = 0; x < N_LABY; x++)
      murs[y][x] = 15;
  for (int i = 0; i < tree_count; i++)
    supprimer_mur(murs, arbre[i].u, arbre[i].v);

  printf("matrice genere");
  sauvegarder_murs("murs.dat", murs);
}



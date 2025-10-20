#include <SDL2/SDL_render.h>
#include "affichage_labyrinthe.h"
#include "../algos/partition_avec_arete.h"
#include <SDL2/SDL.h>
#include <limits.h>
#include <stdio.h>
#include <time.h>



void determiner_tuile_base(int murs[N_LABY][N_LABY], int x, int y, int *ligne_tuile,
                           int *colonne_tuile) {
  int m = murs[y][x];

  if (m == 15) {
    *ligne_tuile = 3;
    *colonne_tuile = 3;
    return;
  }
  if (m == 14) {
    *ligne_tuile = 2;
    *colonne_tuile = 0;
    if (murs[y][x + 1] & 8) {
      murs[y][x + 1] = murs[y][x + 1] - 8;
    }
    if (murs[y + 1][x] & 1) {
      murs[y + 1][x] = murs[y + 1][x] - 1;
    }
    return;
  }
  if (m == 13) {
    *ligne_tuile = 0;
    *colonne_tuile = 3;
    if ((y < N_LABY - 1) && (murs[y + 1][x] & 1)) {
      murs[y + 1][x] = murs[y + 1][x] - 1;
    }
    return;
  }
  if (m == 11) {
    *ligne_tuile = 3;
    *colonne_tuile = 1;
    if ((x < N_LABY - 1) && (murs[y][x + 1] & 8)) {
      murs[y][x + 1] = murs[y][x + 1] - 8;
    }
    return;
  }
  if (m == 7) {
    *ligne_tuile = 0;
    *colonne_tuile = 2;
    if ((x < N_LABY - 1) && (murs[y][x + 1] & 8)) {
      murs[y][x + 1] = murs[y][x + 1] - 8;
    }
    if ((y < N_LABY - 1) && (murs[y + 1][x] & 1)) {
      murs[y + 1][x] = murs[y + 1][x] - 1;
    }
    return;
  }
  if (m == 1) {
    *ligne_tuile = 1;
    *colonne_tuile = 1;
    return;
  }
  if (m == 2) {
    *ligne_tuile = 3;
    *colonne_tuile = 0;
    if ((x < N_LABY - 1) && (murs[y][x + 1] & 8)) {
      murs[y][x + 1] = murs[y][x + 1] - 8;
    }
    return;
  }
  if (m == 4) {
    *ligne_tuile = 1;
    *colonne_tuile = 0;
    if ((y < N_LABY - 1) && (murs[y + 1][x] & 1)) {
      murs[y + 1][x] = murs[y + 1][x] - 1;
    }
    return;
  }
  if (m == 8) {
    *ligne_tuile = 2;
    *colonne_tuile = 1;
    return;
  }
  if (m == 3) {
    *ligne_tuile = 2;
    *colonne_tuile = 3;
    if ((x < N_LABY - 1) && (murs[y][x + 1] & 8)) {
      murs[y][x + 1] = murs[y][x + 1] - 8;
    }
    return;
  }
  if (m == 6) {
    *ligne_tuile = 1;
    *colonne_tuile = 2;
    if ((x < N_LABY - 1) && (murs[y][x + 1] & 8)) {
      murs[y][x + 1] = murs[y][x + 1] - 8;
    }
    if ((y < N_LABY - 1) && (murs[y + 1][x] & 1)) {
      murs[y + 1][x] = murs[y + 1][x] - 1;
    }
    return;
  }
  if (m == 12) {
    *ligne_tuile = 1;
    *colonne_tuile = 3;
    if ((y < N_LABY - 1) && (murs[y + 1][x] & 1)) {
      murs[y + 1][x] = murs[y + 1][x] - 1;
    }
    return;
  }
  if (m == 9) {
    *ligne_tuile = 2;
    *colonne_tuile = 2;
    return;
  }
  if (m == 5) {
    *ligne_tuile = 0;
    *colonne_tuile = 1;
    if ((y < N_LABY - 1) && (murs[y + 1][x] & 1)) {
      murs[y + 1][x] = murs[y + 1][x] - 1;
    }
    return;
  }
  if (m == 10) {
    *ligne_tuile = 0;
    *colonne_tuile = 0;
    if ((x < N_LABY - 1) && (murs[y][x + 1] & 8)) {
      murs[y][x + 1] = murs[y][x + 1] - 8;
    }
    return;
  }
  if (m == 0) {
    *ligne_tuile = 3;
    *colonne_tuile = 2;
    return;
  }

  // Cas par défaut
  *ligne_tuile = 3;
  *colonne_tuile = 3;
}

void ajouter_coins(SDL_Renderer *rendu, int murs_org[N_LABY][N_LABY],
                   int x, int y, SDL_Texture *tileset, int offset_x,
                   int offset_y) {
  int m = murs_org[y][x];
  //int nord = (y > 0) ? murs_org[y - 1][x] : 15;
  int sud = (y < N_LABY - 1) ? murs_org[y + 1][x] : 15;
  int est = (x < N_LABY - 1) ? murs_org[y][x + 1] : 15;
  //int ouest = (x > 0) ? murs_org[y][x - 1] : 15;


  SDL_Rect pos_bas_droite = {offset_x + x * TAILLE_CASE + TAILLE_CASE - 6,
                             offset_y + y * TAILLE_CASE + TAILLE_CASE - 6.2, 6,
                             7};

  SDL_Rect src = {120, 130, 8, 10};

  if (!(m & 2) && !(m & 4) && (est & 4) && (sud & 2)) {
    SDL_RenderCopy(rendu, tileset, &src, &pos_bas_droite);
  }
}


void afficher_labyrinthe_textures(SDL_Renderer *rendu, int murs[N_LABY][N_LABY],
                                  int murs_org[N_LABY][N_LABY], SDL_Texture *tileset,
                                  int window_width, int window_height, SDL_Texture *grille, SDL_Texture *porte) {

  int offset_x = (window_width - N_LABY * TAILLE_CASE) / 1.5;
  int offset_y = (window_height - N_LABY * TAILLE_CASE) / 1.5;

  for (int y = 0; y < N_LABY; y++) {
    for (int x = 0; x < N_LABY; x++) {
      int ligne, colonne;
      determiner_tuile_base(murs, x, y, &ligne, &colonne);

      SDL_Rect src = {colonne * LARGEUR_TUILE, ligne * HAUTEUR_TUILE,
                      LARGEUR_TUILE, HAUTEUR_TUILE};
      SDL_Rect dest = {offset_x + x * TAILLE_CASE, offset_y + y * TAILLE_CASE,
                       TAILLE_CASE, TAILLE_CASE};

      SDL_RenderCopy(rendu, tileset, &src, &dest);
      if(((x==0) && (y==0)) || ((x == N_LABY - 1) && (y == N_LABY - 1))){
        SDL_RenderCopy(rendu, grille, NULL, &dest);
      }
      if((y == 0) && (x == N_LABY - 1)){
        SDL_RenderCopy(rendu, porte, NULL, &dest);
      }
    }
  }


  for (int y = 0; y < N_LABY; y++)
    for (int x = 0; x < N_LABY; x++)
      ajouter_coins(rendu, murs_org, x, y, tileset, offset_x, offset_y);
}




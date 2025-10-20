#ifndef UTILS_H
#define UTILS_H
#include "constantes.h"
#include <SDL2/SDL.h>
#include <stdbool.h>

void index_to_coord(int index, int *x, int *y);
int coord_to_index(int x, int y);
void supprimer_mur(int murs[N_LABY][N_LABY], int u, int v);
bool verfif_collision(SDL_Rect a, SDL_Rect b);
void sauvegarder_murs(const char *filename, int murs[N_LABY][N_LABY]);
int charger_murs(const char *fichier, int murs[N_LABY][N_LABY]);
void preparer_murs(int murs[N_LABY][N_LABY]);

#endif
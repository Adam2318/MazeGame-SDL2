#ifndef AFFICHAGE_LABYRINTHE_H
#define AFFICHAGE_LABYRINTHE_H
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL.h>
#include "../utils/constantes.h"



void determiner_tuile_base(int murs[N_LABY][N_LABY], int x, int y, int *ligne_tuile, int *colonne_tuile);

void ajouter_coins(SDL_Renderer *rendu, int murs_org[N_LABY][N_LABY], int x, int y, SDL_Texture *tileset, int offset_x,int offset_y);

void afficher_labyrinthe_textures(SDL_Renderer *rendu, int murs[N_LABY][N_LABY], int murs_org[N_LABY][N_LABY], SDL_Texture *tileset, int window_width, int window_height,  SDL_Texture *grille, SDL_Texture *porte);



#endif
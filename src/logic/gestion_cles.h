#ifndef GESTION_CLES_H
#define GESTION_CLES_H

#include <stdbool.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_render.h>
#include "gestion_joueurs.h"

#define nb_cles 11

typedef struct cle
{
    bool active;
    int pocesseur;
    int x;
    int y;
    int n;
} cle;

void initier_cle(cle *tab_cles, int coor[nb_cles][2]);
void afficher_cle(SDL_Renderer *rendu, SDL_Texture *texture_key,
                  int window_width, int window_height, cle *cles);

void verifier_cles_recuperees(joueur *j, cle *cles);
int trouve_cle(int k, cle *cles);

#endif

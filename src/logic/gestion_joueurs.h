#ifndef GESTION_JOUEURS_H
#define GESTION_JOUEURS_H
#include "../utils/constantes.h"
#include "gestion_joueurs.h"
#include "../utils/utils.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_ttf.h>

typedef struct garde {
  int x;
  int y;
  int destination;
} garde;

typedef struct joueur {
  int x;
  int y;
  int cles[5];
  int nbr_cles_joueur;
  int score;
} joueur;

void initialiser_joueurs(joueur joueurs[2]);

void afficher_joueur(SDL_Renderer *rendu, SDL_Texture *texture_joueur2,
                     int x_joueur, int y_joueur, int window_width,
                     int window_height);

void initialiser_gardes(garde gardes[2]);
void afficher_gardes(SDL_Renderer *rendu, SDL_Texture *texture_garde, garde gar,
                     int window_width, int window_height);


#endif

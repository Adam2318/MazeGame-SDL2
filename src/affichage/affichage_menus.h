#ifndef AFFICHAGE_MENU_H
#define AFFICHAGE_MENU_H
#include <stdbool.h>
#include "../logic/gestion_cles.h"
#include "../logic/gestion_joueurs.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_ttf.h>


void afficher_menu(SDL_Renderer *renderer, SDL_Texture *texture, int width,
                   int height);

void afficher_compteur(SDL_Renderer *renderer, TTF_Font *font, int secondes,
                       int width, int height);

void afficher_scores_joueurs(SDL_Renderer *renderer, TTF_Font *font,
                             joueur *tab_joueurs, int width, int height);

void afficherBoutons(SDL_Renderer *renderer, int width,
                     SDL_Texture *iconeSonON, bool sonActive,
                     SDL_Texture *iconeSonOFF, SDL_Texture *iconeInfo);

void afficherBoutonsZoom(SDL_Renderer *renderer,
                         SDL_Texture *iconezoom, SDL_Texture *iconedezoom);

void afficherIntroduction(SDL_Renderer *renderer, int width, int height, int dx,
                          int dy, SDL_Texture *background,
                          SDL_Texture *startButton);

void afficherInfos(SDL_Renderer *renderer, int width, int height, int etat,
                   SDL_Texture *infos[5], SDL_Texture *exit, SDL_Texture *next,
                   SDL_Texture *back);

SDL_Texture *load_texture(SDL_Renderer *renderer, const char *path);

void afficherJeu(SDL_Renderer *renderer, int width, int height,
                 Uint32 startTime, SDL_Texture *menu_texture,
                 joueur tab_joueurs[2], TTF_Font *font,
                 SDL_Texture *texture_key , cle *cles);
                 
void afficherFin(SDL_Renderer *renderer,
                 SDL_Texture *finL, SDL_Texture *finW, int p, 
                 SDL_Texture *backButton);

#endif
#include "gestion_joueurs.h"


void initialiser_joueurs(joueur joueurs[2]) {
    joueurs[0].x = N_LABY-1;
    joueurs[0].y = N_LABY-1;
    joueurs[0].nbr_cles_joueur = 0;
    joueurs[0].score = 0;

    joueurs[1].x = 0;
    joueurs[1].y = 0;
    joueurs[1].nbr_cles_joueur = 0;
    joueurs[1].score = 0;
}




void afficher_joueur(SDL_Renderer *rendu, SDL_Texture *texture_joueur2,
                     int x_joueur, int y_joueur, int window_width,
                     int window_height) {
  int offset_x = (window_width - N_LABY * TAILLE_CASE) / 1.5;
  int offset_y = (window_height - N_LABY * TAILLE_CASE) / 1.5;
  SDL_Rect dest;
  dest.x = offset_x + x_joueur * TAILLE_CASE + TAILLE_CASE / 4;
  dest.y = offset_y + y_joueur * TAILLE_CASE + TAILLE_CASE / 4;
  dest.w = TAILLE_CASE / 1.5;
  dest.h = TAILLE_CASE / 1.5;
  SDL_RenderCopy(rendu, texture_joueur2, NULL, &dest);
}




void afficher_gardes(SDL_Renderer *rendu, SDL_Texture *texture_garde,
                     garde gar, int window_width,
                     int window_height) {
  int offset_x = (window_width - N_LABY * TAILLE_CASE) / 1.5;
  int offset_y = (window_height - N_LABY * TAILLE_CASE) / 1.5;
  SDL_Rect dest;
  dest.x = offset_x + gar.x * TAILLE_CASE + TAILLE_CASE / 4;
  dest.y = offset_y + gar.y * TAILLE_CASE + TAILLE_CASE / 4;
  dest.w = TAILLE_CASE / 1.5;
  dest.h = TAILLE_CASE / 1.5;
  SDL_RenderCopy(rendu, texture_garde, NULL, &dest);
}




#include "gestion_cles.h"
#include "../utils/constantes.h"
#include "../utils/utils.h"
#include <stdbool.h>
#include "gestion_joueurs.h"
#include "gestion_cles.h"

void initier_cle(cle *tab_cles, int coor[nb_cles][2])
{
  for (int i = 0; i < nb_cles; ++i)
  {
    tab_cles[i].active = true;
    tab_cles[i].pocesseur = -1;
    tab_cles[i].x = coor[i][0];
    tab_cles[i].y = coor[i][1];
    tab_cles[i].n = coord_to_index(coor[i][0], coor[i][1]);
  }
}

void afficher_cle(SDL_Renderer *rendu, SDL_Texture *texture_key,
                  int window_width, int window_height, cle *cles)
{
  for (int i = 0; i < 11; i++)
  {
    if (cles[i].active)
    {
      int offset_x = (window_width - N_LABY * TAILLE_CASE) / 1.5;
      int offset_y = (window_height - N_LABY * TAILLE_CASE) / 1.5;
      SDL_Rect dest;
      dest.x = offset_x + cles[i].x * TAILLE_CASE + TAILLE_CASE / 4;
      dest.y = offset_y + cles[i].y * TAILLE_CASE + TAILLE_CASE / 4;
      dest.w = TAILLE_CASE / 1.5;
      dest.h = TAILLE_CASE / 1.5;
      SDL_RenderCopy(rendu, texture_key, NULL, &dest);
    }
  }
}

void verifier_cles_recuperees(joueur *j, cle *cles)
{
  for (int i = 0; i < nb_cles; i++)
  {
    if (cles[i].active && cles[i].x == j->x && cles[i].y == j->y)
    {
      cles[i].active = false;
      j->nbr_cles_joueur++;
      j->score++;
      j->cles[j->nbr_cles_joueur] = cles[i].n;
    }
  }
}

int trouve_cle(int k, cle *cles){
  for(int i = 0; i<nb_cles; i++){
    if(cles[i].n == k){
      return i;
    }
  }
  return -1;
}
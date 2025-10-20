#include "logique_jeu.h"

bool verifier_victoire(joueur *j) {
    if ((j->nbr_cles_joueur >= 5) && (j->x == N_LABY - 1) && (j->y == 0)){
        return true;
    }
    return false;
}

void verifier_coll_garde(joueur *j, garde gardiens[2], cle *cles)
{
  for (int i = 0; i < 2; i++)
  {
    if (gardiens[i].x == j->x && gardiens[i].y == j->y)
    {
      //printf("COLLISION détectée entre joueur1 et garde %d en (%d,%d)\n", i, j->x, j->y);
      j->x = N_LABY - 1;
      j->y = N_LABY - 1;
      for (int k = 0; k < j->nbr_cles_joueur; k++)
      {
        cles[trouve_cle(j->cles[k], cles)].active = true;
        j->cles[k] = -1;
      }
      j->nbr_cles_joueur = 0;
      j->score = 0;
    }
  }
}

bool collision_avec_garde(joueur *j, garde gardiens[], int nb_gardes) {
    for (int i = 0; i < nb_gardes; i++) {
        if (j->x == gardiens[i].x && j->y == gardiens[i].y) return true;
    }
    return false;
}


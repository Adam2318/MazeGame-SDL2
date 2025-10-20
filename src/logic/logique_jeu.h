#ifndef LOGIQUE_JEU_H
#define LOGIQUE_JEU_H

#include "gestion_cles.h"
#include "gestion_joueurs.h"

bool verifier_victoire(joueur *j);
void verifier_coll_garde(joueur *j, garde gardiens[2], cle *cles);
bool collision_avec_garde(joueur *j, garde gardiens[], int nb_gardes);


#endif

#ifndef STRUCTURES_H
#define STRUCTURES_H
#include <stdlib.h>
#include <stdio.h>
#include<stdbool.h>
#include <math.h>
#include "../utils/constantes.h"


#define N_LABY 20
#define TAILLE 3000
#define MAX_POIDS 9
#define DENSITE 5
#define INF 99999


//structures:

typedef struct noeud{
    int distance[N];
    int visite[N];
}noeud;

typedef struct file{
    int tab[TAILLE];
    int tete;
    int queue;
}file;

typedef struct tas {
    int tab[N];
    int taille;
}tas;

typedef struct {
    int tab[N];         // les sommets
    int priorite[N];    // les priorités associées
    int position[N];    // position de chaque sommet dans tab (pour mise à jour)
    int taille;
} tas_prioritaire;




//fonctions sur les noeuds:

void initialiser_noeuds(noeud* n,int origine);


//fonctions sur les files:

void initialiser_file(file * f);
int filevide(file *f);
int taille_file(file *f);
int existe(file* f,int x);
void enfiler(file * f , int x);
int defiler(file *f);

//fonctions sur les tas:

void echanger(int *a, int *b);
void entasser_haut(tas *t, int i, noeud *n);
void entasser_bas(tas *t, int i, noeud *n);
void inserer(tas *t, int sommet, noeud *n);
int extraire_min(tas *t, noeud *n);
void afficher_tas(tas *t, noeud *n);

//fonctions sur les tas de priorite;

void initialiser_tas_prioritaire(tas_prioritaire *t);

void echanger_tas_prioritaire(tas_prioritaire *t, int i, int j);

void entasser_haut_tas_prioritaire(tas_prioritaire *t, int i);

void entasser_bas_tas_prioritaire(tas_prioritaire *t, int i);

void inserer_tas_prioritaire(tas_prioritaire *t, int sommet, int prio);

int extraire_min_tas_prioritaire(tas_prioritaire *t);


//fonctions sur les distances:
int max(int a, int b);
int estimation(int x1,int x2, int y1, int y2,int type);
void initialiser_positions(int positions[N][2]);

//algorithmes de base:

//algoritmes du jeu:



//fonctions auxilieres:
int imin(int tab[N]);

#endif
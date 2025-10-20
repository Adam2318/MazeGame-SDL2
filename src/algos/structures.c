#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include "structures.h"


/*----------------------------------------------*/
//fonctions sur les noeuds:

void initialiser_noeuds(noeud* n,int origine){
    for(int i=0;i<N;++i){
        n->visite[i]=0;
        n->distance[i]=INF;
    }
    n->distance[origine]=0;
}

//fonctions sur les files:

bool est_file_vide(file *f) {
    return f->tete == f->queue;
}

int taille_file(file *f) {
    if (f->queue >= f->tete) {
        return f->queue - f->tete;
    } else {
        return TAILLE - f->tete + f->queue;
    }
}



void initialiser_file(file * f){
    f->tete=0;
    f->queue=0;
}

int filevide(file *f){
    return f->tete==f->queue;
}

int existe(file* f, int valeur) {
    for (int i = f->tete; i != f->queue; i = (i + 1) % TAILLE) {
        if (f->tab[i] == valeur) {
            return 1;
        }
    }
    return 0;
}

void enfiler(file * f , int x){
    if(f->queue==TAILLE){
        printf("file pleine\n");
        return;
    }
    f->tab[f->queue]=x;
    f->queue = (f->queue + 1) % TAILLE;
}

int defiler(file *f){
    if(filevide(f)){
        printf("file vide\n");
        return 0;
    }
    int x=f->tab[f->tete];
    f->tete = (f->tete + 1) % TAILLE;
    return x;
}

//fonctions sur les tas:
void echanger(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void entasser_haut(tas *t, int i, noeud *n) {
    while (i > 0 && n->distance[t->tab[i]] < n->distance[t->tab[(i - 1) / 2]]) {
        echanger(&t->tab[i], &t->tab[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

void entasser_bas(tas *t, int i, noeud *n) {
    int min = i;
    int g = 2 * i + 1;
    int d = 2 * i + 2;

    if (g < t->taille && n->distance[t->tab[g]] < n->distance[t->tab[min]])
        min = g;
    if (d < t->taille && n->distance[t->tab[d]] < n->distance[t->tab[min]])
        min = d;

    if (min != i) {
        echanger(&t->tab[i], &t->tab[min]);
        entasser_bas(t, min, n);
    }
}

void inserer(tas *t, int sommet, noeud *n) {
    t->tab[t->taille] = sommet;
    entasser_haut(t, t->taille, n);
    t->taille++;
}

int extraire_min(tas *t, noeud *n) {
    int min = t->tab[0];
    t->tab[0] = t->tab[--t->taille];
    entasser_bas(t, 0, n);
    return min;
}
void afficher_tas(tas *t, noeud *n) {
    printf("Tas actuel : [ ");
    for (int i = 0; i < t->taille; i++) {
        int s = t->tab[i];
        printf("(%d, dist=%d) ", s, n->distance[s]);
    }
    printf("]\n");
}

//fonctions sur les tas prioritaires:
void initialiser_tas_prioritaire(tas_prioritaire *t) {
    t->taille = 0;
    for (int i = 0; i < N; i++)
        t->position[i] = -1;
}

void echanger_tas_prioritaire(tas_prioritaire *t, int i, int j) {
    int tmp_sommet = t->tab[i];
    int tmp_prio = t->priorite[i];

    t->tab[i] = t->tab[j];
    t->priorite[i] = t->priorite[j];
    t->tab[j] = tmp_sommet;
    t->priorite[j] = tmp_prio;

    t->position[t->tab[i]] = i;
    t->position[t->tab[j]] = j;
}

void entasser_haut_tas_prioritaire(tas_prioritaire *t, int i) {
    while (i > 0) {
        int parent = (i - 1) / 2;
        if (t->priorite[i] >= t->priorite[parent])
            break;
        echanger_tas_prioritaire(t, i, parent);
        i = parent;
    }
}

void entasser_bas_tas_prioritaire(tas_prioritaire *t, int i) {
    while (1) {
        int gauche = 2 * i + 1;
        int droite = 2 * i + 2;
        int plus_petit = i;

        if (gauche < t->taille && t->priorite[gauche] < t->priorite[plus_petit])
            plus_petit = gauche;
        if (droite < t->taille && t->priorite[droite] < t->priorite[plus_petit])
            plus_petit = droite;
        if (plus_petit == i)
            break;
        echanger_tas_prioritaire(t, i, plus_petit);
        i = plus_petit;
    }
}

void inserer_tas_prioritaire(tas_prioritaire *t, int sommet, int prio) {
    if (t->position[sommet] != -1) {
        if (prio < t->priorite[t->position[sommet]]) {
            t->priorite[t->position[sommet]] = prio;
            entasser_haut_tas_prioritaire(t, t->position[sommet]);
        }
        return;
    }
    int i = t->taille++;
    t->tab[i] = sommet;
    t->priorite[i] = prio;
    t->position[sommet] = i;
    entasser_haut_tas_prioritaire(t, i);
}

int extraire_min_tas_prioritaire(tas_prioritaire *t) {
    int sommet_min = t->tab[0];
    t->position[sommet_min] = -1;
    t->taille--;
    if (t->taille > 0) {
        t->tab[0] = t->tab[t->taille];
        t->priorite[0] = t->priorite[t->taille];
        t->position[t->tab[0]] = 0;
        entasser_bas_tas_prioritaire(t, 0);
    }
    return sommet_min;
}




//fonctions sur les distances:
int max(int a, int b){
    return a>b?a:b;
}

int estimation(int x1,int x2, int y1, int y2,int type){
    int delta_x=abs(x1-x2);
    int delta_y=abs(y1-y2);
    switch(type){
        case 0: //Manhattan
            return delta_x+delta_y;
        case 1: //Euclidienne
            return (int)(sqrt(delta_x*delta_x+delta_y*delta_y));
        case 2: //Tchebychev
            return max(delta_x,delta_y);
        default:
            return 0;
    }
}
void initialiser_positions(int positions[N][2]) {
    int taille = (int)sqrt(N);
    for (int i = 0; i < N; ++i) {
        positions[i][0] = i / taille;
        positions[i][1] = i % taille;
    }
}

//fonctions auxilieres:

int imin(int tab[N]){
    int imin=0;
    for(int k=0;k<N;++k){
        if(tab[k]>0 && tab[k]<tab[imin]){
            imin=k;
        }
    }
    return imin;
}
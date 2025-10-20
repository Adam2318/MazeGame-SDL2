#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "partition_avec_arete.h"
#include "../utils/constantes.h"

void generer_graphe(arete graphe[], int *edge_count)
{
    srand(time(0));
    *edge_count = 0;

    for (int i = 0; i < N_LABY; i++)
    {
        for (int j = i + 1; j < N_LABY; j++)
        {
            if (rand() % 2)
            {
                graphe[*edge_count].u = i;
                graphe[*edge_count].v = j;
                (*edge_count)++;
            }
        }
    }
}

void init_partition(partition *p)
{
    for (int i = 0; i < N_LABY; i++)
    {
        p->parent[i] = i;
        p->hauteur[i] = 0;
    }
}

int trouver_classe(partition *p, int i)
{
    if (p->parent[i] != i)
        p->parent[i] = trouver_classe(p, p->parent[i]);
    return p->parent[i];
}

int fusion(partition *p, int i, int j)
{
    int ri = trouver_classe(p, i);
    int rj = trouver_classe(p, j);

    if (ri != rj)
    {
        if (p->hauteur[ri] < p->hauteur[rj])
        {
            p->parent[ri] = rj;
        }
        else if (p->hauteur[ri] > p->hauteur[rj])
        {
            p->parent[rj] = ri;
        }
        else
        {
            p->parent[rj] = ri;
            p->hauteur[ri]++;
        }
        return 1;
    }
    return 0;
}

void afficher_partition(partition *p, int compression)
{
    if (compression)
    {
        for (int i = 0; i < N_LABY; i++)
        {
            trouver_classe(p, i);
        }
    }

    printf("\nÉtat actuel de la partition :\n");
    printf("Indice : ");
    for (int i = 0; i < N_LABY; i++)
        printf("%2d ", i);
    printf("\nParent :");
    for (int i = 0; i < N_LABY; i++)
        printf("%2d ", p->parent[i]);
    printf("\n");
}

void partitionner(partition *p, arete graphe[], int edge_count, arete arbre[], int *tree_count)
{
    *tree_count = 0;

    for (int k = 0; k < edge_count; k++)
    {
        int u = graphe[k].u;
        int v = graphe[k].v;

        printf("Fusion de %d et %d\n", u, v);
        if (fusion(p, u, v))
        {
            arbre[*tree_count].u = u;
            arbre[*tree_count].v = v;
            (*tree_count)++;
        }
        afficher_partition(p, 0);
    }
}

void generer_dot(arete graphe[], int edge_count, arete arbre[], int tree_count)
{
    FILE *f = fopen("graphe.dot", "w");
    if (!f)
    {
        perror("Erreur fichier graphe.dot");
        return;
    }

    fprintf(f, "graph G {\n  node [shape=circle];\n");
    for (int i = 0; i < edge_count; i++)
    {
        fprintf(f, "  %d -- %d;\n", graphe[i].u, graphe[i].v);
    }
    fprintf(f, "}\n");
    fclose(f);

    FILE *g = fopen("arbre.dot", "w");
    if (!g)
    {
        perror("Erreur fichier arbre.dot");
        return;
    }

    fprintf(g, "graph G {\n  node [shape=circle];\n");
    for (int i = 0; i < tree_count; i++)
    {
        fprintf(g, "  %d -- %d;\n", arbre[i].u, arbre[i].v);
    }
    fprintf(g, "}\n");
    fclose(g);
}

void fisher_yates(arete G[], int n)
{
  srand(time(0));
  for (int i = n - 1; i > 0; i--)
  {
    int j = rand() % (i + 1);
    arete tmp = G[i];
    G[i] = G[j];
    G[j] = tmp;
  }
}

int generation_grille_vide(arete G[]) {
  int edge_count = 0;
  for (int x = 0; x < N_LABY; x++) {
    for (int y = 0; y < N_LABY; y++) {
      int i = x * N + y;

      if (x + 1 < N) { // bas
        G[edge_count++] = (arete){i, (x + 1) * N_LABY + y};
      }
      if (y + 1 < N) { // droite
        G[edge_count++] = (arete){i, x * N_LABY + (y + 1)};
      }
    }
  }
  return edge_count;
}

void construire_arbre_couvrant(arete G[], int edge_count, arete arbre[],
                               int *tree_count) {
  partition p;
  init_partition(&p);
  *tree_count = 0;

  for (int i = 0; i < edge_count; i++) {
    if (fusion(&p, G[i].u, G[i].v)) {
      arbre[*tree_count] = G[i];
      (*tree_count)++;
    }
  }
}



/*
int main()
{
    arete graphe[MAX_EDGES];
    arete arbre[MAX_EDGES]; 
    int edge_count, tree_count;
    partition p;

    generer_graphe(graphe, &edge_count);
    init_partition(&p);
    partitionner(&p, graphe, edge_count, arbre, &tree_count);
    afficher_partition(&p, 1);
    generer_dot(graphe, edge_count, arbre, tree_count);

    printf("Fichiers 'graphe.dot' et 'arbre.dot' générés avec succès.\n");
    printf("Utilisez :\n");
    printf("  dot -Tpng graphe.dot -o graphe.png\n");
    printf("  dot -Tpng arbre.dot -o arbre.png\n");

    return 0;
}

*/

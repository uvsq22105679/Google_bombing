#ifndef PAGERANK_H
#define PAGERANK_H

#include <stdlib.h>

/* Structures */
typedef struct {
    int n;
    double *data;
} Vecteur;

typedef struct {
    int noeud;
    double valeur;
} Dico;

/* Fonctions */
void multiplication(Vecteur *res, Vecteur *courant, double **p, int n, double alpha, Vecteur *f);
double norme(Vecteur *pi_1, Vecteur *pi_2, int n);
int compare(const void *a, const void *b);
double** lire_fichier(const char *nom_fichier, int *n, int *m);
double** construire_transition(double **mat, int n);
double* calculer_pagerank(double **mat, int n, double alpha);
int get_classement(int noeud, Dico *top_noeuds, int n);

#endif
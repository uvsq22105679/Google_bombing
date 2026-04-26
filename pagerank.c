#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "pagerank.h"

/* =============================================================
 *  multiplication : calcule une itération du PageRank
 *
 *  Formule : π' = α * π * P + (α * π·f + (1-α)) * (1/n) * e
 *
 *  Paramètres :
 *    res     : vecteur résultat π'
 *    courant : vecteur courant π
 *    p       : matrice de transition (n x n)
 *    n       : nombre de noeuds
 *    alpha   : facteur d'amortissement
 *    f       : vecteur des dangling nodes (f[i]=1 si noeud i sans lien sortant)
 * ============================================================= */
void multiplication(Vecteur *res, Vecteur *courant, double **p, int n, double alpha, Vecteur *f) {

    /* Calcul de π·f (contribution des dangling nodes) */
    double pi_f = 0.0;
    for (int i = 0; i < n; i++) {
        pi_f += courant->data[i] * f->data[i];
    }

    /* Terme de téléportation : α * π·f / n + (1-α) / n */
    double part_1 = alpha * pi_f * (1.0 / n) + (1.0 - alpha) * (1.0 / n);

    /* Calcul de π' = α * π * P + part_1 */
    for (int k = 0; k < n; k++) {
        double temp = 0.0;
        for (int i = 0; i < n; i++) {
            temp += courant->data[i] * p[i][k];
        }
        res->data[k] = alpha * temp + part_1;
    }

    /* Normalisation pour garantir que π' est une distribution de probabilité */
    double somme = 0.0;
    for (int i = 0; i < n; i++) somme += res->data[i];
    for (int i = 0; i < n; i++) res->data[i] /= somme;
}


/* =============================================================
 *  norme : calcule la norme L1 entre deux vecteurs
 *
 *  Utilisée comme critère de convergence : ||π_{t+1} - π_t||_1
 *
 *  Paramètres :
 *    pi_1, pi_2 : les deux vecteurs à comparer
 *    n          : taille des vecteurs
 *  Retourne : la somme des valeurs absolues des différences
 * ============================================================= */
double norme(Vecteur *pi_1, Vecteur *pi_2, int n) {
    double somme = 0.0;
    for (int i = 0; i < n; i++) {
        somme += fabs(pi_1->data[i] - pi_2->data[i]);
    }
    return somme;
}


/* =============================================================
 *  compare : comparateur pour qsort, tri décroissant par valeur PageRank
 * ============================================================= */
int compare(const void *a, const void *b) {
    double s1 = ((Dico*)a)->valeur;
    double s2 = ((Dico*)b)->valeur;
    if (s1 < s2) return  1;
    if (s1 > s2) return -1;
    return 0;
}



/* Lit le fichier et retourne la matrice d'adjacence */
double** lire_fichier(const char *nom_fichier, int *n, int *m) {
    FILE *fichier = fopen(nom_fichier, "r");
    if (fichier == NULL) { printf("Erreur : fichier introuvable\n"); return NULL; }

    fscanf(fichier, "%d %d", n, m);

    double **mat = malloc(*n * sizeof(double*));
    for (int k = 0; k < *n; k++) mat[k] = calloc(*n, sizeof(double));

    int i, j, val;
    char ligne[256];
    while (fgets(ligne, sizeof(ligne), fichier)) {
        int lu = sscanf(ligne, "%d %d %d", &i, &j, &val);
        if (lu == 3)      mat[i-1][j-1] = val;
        else if (lu == 2) mat[i-1][j-1] = 1;
    }
    fclose(fichier);
    return mat;
}



/* Construit la matrice de transition à partir de la matrice d'adjacence */
double** construire_transition(double **mat, int n) {
    double **p = malloc(n * sizeof(double*));
    for (int r = 0; r < n; r++) {
        p[r] = malloc(n * sizeof(double));
        double somme = 0.0;
        for (int c = 0; c < n; c++) somme += mat[r][c];
        for (int k = 0; k < n; k++) {
            if (somme == 0) p[r][k] = 1.0 / n;
            else            p[r][k] = mat[r][k] / somme;
        }
    }
    return p;
}

/* Calcule le PageRank et retourne le vecteur pi final */
double* calculer_pagerank(double **mat, int n, double alpha) {
    double **p = construire_transition(mat, n);

    /* vecteur f */
    Vecteur *vect_f = malloc(sizeof(Vecteur));
    vect_f->n    = n;
    vect_f->data = malloc(n * sizeof(double));
    for (int i = 0; i < n; i++) vect_f->data[i] = 1.0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (mat[i][j] != 0) { vect_f->data[i] = 0.0; break; }

    /* pi_pair et pi_impair */
    Vecteur *pi_pair   = malloc(sizeof(Vecteur));
    pi_pair->n         = n;
    pi_pair->data      = malloc(n * sizeof(double));
    for (int i = 0; i < n; i++) pi_pair->data[i] = 1.0 / n;

    Vecteur *pi_impair = malloc(sizeof(Vecteur));
    pi_impair->n       = n;
    pi_impair->data    = malloc(n * sizeof(double));
    for (int i = 0; i < n; i++) pi_impair->data[i] = 0.0;

    /* itérations */
    double eps = 1e-9;
    int tour = 0;
    multiplication(pi_impair, pi_pair, p, n, alpha, vect_f);
    double la_norme = norme(pi_pair, pi_impair, n);

    while (la_norme > eps && tour < 100) {
        if (tour % 2 == 0) multiplication(pi_pair,   pi_impair, p, n, alpha, vect_f);
        else               multiplication(pi_impair, pi_pair,   p, n, alpha, vect_f);
        la_norme = norme(pi_pair, pi_impair, n);
        tour++;
    }

    /* récupère le bon vecteur final */
    Vecteur *pi_final = (tour % 2 == 0) ? pi_impair : pi_pair;

    /* copie le résultat dans un tableau simple à retourner */
    double *resultat = malloc(n * sizeof(double));
    for (int i = 0; i < n; i++) resultat[i] = pi_final->data[i];

    /* libération */
    for (int i = 0; i < n; i++) free(p[i]);
    free(p);
    free(vect_f->data); free(vect_f);
    free(pi_pair->data); free(pi_pair);
    free(pi_impair->data); free(pi_impair);

    return resultat;
}

int get_classement(int noeud, Dico *top_noeuds, int n) {
    for (int i = 0; i < n; i++) {
        if (top_noeuds[i].noeud == noeud - 1) {  
            return i + 1;  
        }
    }
    return -1;  
}



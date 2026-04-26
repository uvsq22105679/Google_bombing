 
#include "pagerank.h"
#include <stdio.h>

/*attaque sur noeud cible = 7(dont la pertinence est la plus fort), attaque isolés*/
int cible=29;
double** ajout_noeud(double** mat,int n,int nb_att){
    int n_total=n+nb_att;
    double **new_mat=malloc(n_total*sizeof(double*));
    for (int i=0;i<n_total;i++){
        new_mat[i]=calloc(n_total,sizeof(double));
    }
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            new_mat[i][j] = mat[i][j];

    for (int i = 0; i < nb_att; i++)
        new_mat[n + i][cible - 1] = 1;  
    return new_mat;

}

int main() {
    int n, m;
    int nb_attaquants=10;
    double alpha=0.85;

    /* Lecture du graphe */
    double **mat = lire_fichier("Harvard500.txt", &n, &m);

    /* Calcul du PageRank de base */
    double *pi_avant = calculer_pagerank(mat, n, alpha);
    // Dico *top = malloc(n * sizeof(Dico));
    // for (int i = 0; i < n; i++) { top[i].noeud = i; top[i].valeur = pi_avant[i]; }
    // qsort(top, n, sizeof(Dico), compare);

    // printf("pos dans classement avant: %d",get_classement(cible,top,n));
    printf("PageRank noeud %d AVANT : %f\n", cible, pi_avant[cible - 1]);

    double **mat_attaque=ajout_noeud(mat,n,nb_attaquants);
    int n_total=n+nb_attaquants;
    double *pi_apres=calculer_pagerank(mat_attaque,n_total,alpha);
    printf("PageRank noeud %d APRES : %f\n", cible, pi_apres[cible - 1]);

    


    free(pi_avant);
    free(pi_apres);
    for (int i = 0; i < n; i++) free(mat[i]);
    free(mat);
    for (int i = 0; i < n_total; i++) free(mat_attaque[i]);
    free(mat_attaque);

    return 0;
}
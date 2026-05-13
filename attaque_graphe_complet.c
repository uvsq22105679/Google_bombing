#include "pagerank.h"
#include <stdio.h>

double** ajout_noeuds(int cible, double** mat, int n, int nb_att) {
    int n_total = n + nb_att;
    double **new_mat = malloc(n_total * sizeof(double*));
    for (int i = 0; i < n_total; i++)
        new_mat[i] = calloc(n_total, sizeof(double));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            new_mat[i][j] = mat[i][j];

    

    for (int i = 0; i < nb_att; i++){
        double somme = 0.0;
        new_mat[n + i][cible - 1] = 1;
        for (int j=0;j<nb_att;j++){
            if (i!=j)
            new_mat[n + i][n+j] = 1;
        }
    }
        
    return new_mat;
}


int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: ./programme <noeud_cible> <nb_attaquants>\n");
        return 1;
    }

    int cible        = atoi(argv[1]);
    int nb_attaquant = atoi(argv[2]);
    double alpha     = 0.85;
    int n, m;

    // Nom du fichier CSV automatique
    char nom_fichier[50];
    sprintf(nom_fichier, "resultats_graphe_complet%d.csv", cible);
    FILE *f = fopen(nom_fichier, "w");
    fprintf(f, "n_attaquants,pr_avant,pr_apres,gain_relatif,rang_avant,rang_apres\n");

    // Valeurs de n à tester
    int *valeurs_attaquant = malloc(nb_attaquant * sizeof(int));
    for (int i = 1; i < nb_attaquant+1; i++){
        // if (i == 0) {
        // valeurs_attaquant[i] = 1;
        // } else {
        //     valeurs_attaquant[i] = i * 10;
        valeurs_attaquant[i] = i;
        }

    // Lecture du graphe
    double **mat = lire_fichier("Harvard500.txt", &n, &m);

    // PageRank de base
    double *pi_avant = calculer_pagerank(mat, n, alpha);
    Dico *top = malloc(n * sizeof(Dico));
    for (int i = 0; i < n; i++) { top[i].noeud = i+1; top[i].valeur = pi_avant[i]; }
    qsort(top, n, sizeof(Dico), compare);
    // for (int i=489;i<500;i++){
    //     printf("Le noeud %d a le classement %d et valeur %f \n" ,top[i].noeud,i+1,top[i].valeur);
    // }
    int rang_avant = get_classement(cible, top, n);
    

    printf("PageRank noeud %d AVANT : %.6f | rang : %d\n", cible, pi_avant[cible-1], rang_avant);
    fprintf(f, "%d,%.8f,%.8f,%.4f,%d,%d\n",
                0, pi_avant[cible-1], pi_avant[cible-1],
                0, rang_avant, rang_avant);
    // Boucle sur les valeurs de n
    for (int t = 1; t < nb_attaquant+1; t++) {
        int nb_att   = valeurs_attaquant[t];
        int n_total  = n + nb_att;

        double **mat_attaque = ajout_noeuds(cible, mat, n, nb_att);
        double *pi_apres     = calculer_pagerank(mat_attaque, n_total, alpha);

        // double gain = ((pi_apres[cible-1] - pi_avant[cible-1]) / pi_avant[cible-1]) * 100.0;
        double gain = ((pi_apres[cible-1] /pi_avant[cible-1]) );

        Dico *top_apres = malloc(n * sizeof(Dico));
        for (int i = 0; i < n; i++) { top_apres[i].noeud = i+1; top_apres[i].valeur = pi_apres[i]; }
        qsort(top_apres, n, sizeof(Dico), compare);
        int rang_apres = get_classement(cible, top_apres, n);

        // printf("n=%3d | PR apres=%.6f | gain=+%.2f%% | rang=%d\n",
        //        nb_att, pi_apres[cible-1], gain, rang_apres);
        for (int i=0;i<500;i++){
        // printf("Le noeud %d a le classement %d et valeur %f \n" ,top_apres[i].noeud,i+1,top_apres[i].valeur);
        }
        fprintf(f, "%d,%.8f,%.8f,%.4f,%d,%d\n",
                nb_att, pi_avant[cible-1], pi_apres[cible-1],
                gain, rang_avant, rang_apres);
        // if (t==nb_attaquant)printf("facteur de %f", pi_avant[cible-1]/ pi_apres[cible-1]);

        // Liberation
        for (int i = 0; i < n_total; i++) free(mat_attaque[i]);
        free(mat_attaque);
        free(pi_apres);
        free(top_apres);
    }

    fclose(f);

    // Liberation finale
    for (int i = 0; i < n; i++) free(mat[i]);
    free(mat);
    free(pi_avant);
    free(top);
    free(valeurs_attaquant);

    return 0;
}

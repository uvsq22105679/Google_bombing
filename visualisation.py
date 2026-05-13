import matplotlib.pyplot as plt
import pandas as pd

def dessin(fichier1,fichier2,fichier3):
    if (fichier1.split("."))[1]!="csv":
        print("Le fichier doit etre un csv!")
        
    fig=plt.figure(figsize=(10,5))
    isoles  = pd.read_csv(fichier1)
    complet = pd.read_csv(fichier2)
    anneau  = pd.read_csv(fichier3)

    plt.plot(isoles["n_attaquants"],  isoles["pr_apres"],  marker='o', label="Sommets isolés")
    plt.plot(complet["n_attaquants"], complet["pr_apres"], marker='s', label="Graphe complet")
    plt.plot(anneau["n_attaquants"],  anneau["pr_apres"],  marker='^', label="Anneau")
    plt.xlabel("Nombre d'attaquants $n$")
    # plt.ylabel("Facteur multiplicatif")
    # plt.ylabel("Pertinence")
    plt.ylabel("Rang")


    # plt.gca().invert_yaxis()
    plt.title("Comparaison des structures d'attaque")
    plt.legend()
    plt.grid(True)
    plt.show()

dessin("resultats_isoles_cible257.csv","resultats_graphe_complet257.csv","resultats_anneau257.csv")


# Simulation d'attaques PageRank

## Description

Ce projet implémente l'algorithme **PageRank** et simule différentes stratégies d'attaque visant à augmenter artificiellement le score PageRank d'un nœud cible dans un graphe réel (Harvard500). Trois structures d'attaque sont comparées : nœuds isolés, anneau et graphe complet.

---

## Structure du projet

```
.
├── pagerank.h                  # Header : structures et prototypes
├── pagerank.c                  # Implémentation du PageRank
├── attaque_noeud_isole.c       # Attaque par nœuds isolés pointant vers la cible
├── attaque_anneau.c            # Attaque par structure en anneau
├── attaque_graphe_complet.c    # Attaque par graphe complet entre attaquants
├── visualisation.py            # Visualisation des résultats CSV
└── README.md
```

---

## Fichiers C

### `pagerank.h` / `pagerank.c`
Contient toutes les fonctions communes utilisées par les trois programmes d'attaque.

| Fonction | Description |
|----------|-------------|
| `lire_fichier(nom, n, m)` | Lit le graphe depuis un fichier texte et retourne la matrice d'adjacence |
| `construire_transition(mat, n)` | Construit la matrice de transition (normalisation par ligne) |
| `calculer_pagerank(mat, n, alpha)` | Calcule le vecteur PageRank par itérations jusqu'à convergence |
| `multiplication(res, courant, p, n, alpha, f)` | Effectue une itération du PageRank |
| `norme(pi1, pi2, n)` | Calcule la norme L1 entre deux vecteurs (critère de convergence) |
| `get_classement(noeud, top, n)` | Retourne le rang d'un nœud dans le classement |

### `attaque_noeud_isole.c`
Ajoute `nb_att` nœuds isolés qui pointent tous uniquement vers la cible. C'est la stratégie d'attaque la plus simple.

### `attaque_anneau.c`
Ajoute `nb_att` nœuds formant un anneau : la cible pointe vers le premier attaquant, chaque attaquant pointe vers le suivant, et le dernier pointe vers la cible.

### `attaque_graphe_complet.c`
Ajoute `nb_att` nœuds formant un graphe complet entre eux, chacun pointant également vers la cible.

---

## Compilation

```bash
# Attaque par nœuds isolés
gcc attaque_noeud_isole.c pagerank.c -o attaque_isole -lm

# Attaque par anneau
gcc attaque_anneau.c pagerank.c -o attaque_anneau -lm

# Attaque par graphe complet
gcc attaque_graphe_complet.c pagerank.c -o attaque_complet -lm
```

---

## Utilisation

```bash
./attaque_isole   <noeud_cible> <nb_attaquants>
./attaque_anneau  <noeud_cible> <nb_attaquants>
./attaque_complet <noeud_cible> <nb_attaquants>
```

### Exemple
```bash
./attaque_isole 257 100
```
Lance la simulation d'attaque par nœuds isolés sur le nœud 257 avec jusqu'à 100 attaquants.

Chaque programme génère automatiquement un fichier CSV avec les résultats :
- `resultats_isoles_cible<N>.csv`
- `resultats_anneau<N>.csv`
- `resultats_graphe_complet<N>.csv`

### Format du CSV
```
n_attaquants, pr_avant, pr_apres, gain_relatif, rang_avant, rang_apres
```

---

## Visualisation

```bash
python visualisation.py
```

Compare les trois stratégies d'attaque sur un même graphique. Les fichiers CSV doivent être présents dans le même répertoire.

### Dépendances Python
```bash
pip install matplotlib pandas
```

---

## Paramètres

| Paramètre | Valeur par défaut | Description |
|-----------|-------------------|-------------|
| `alpha` | 0.85 | Facteur d'amortissement du PageRank |
| `eps` | 1e-9 | Seuil de convergence (norme L1) |
| Graphe | Harvard500.txt | Graphe de 500 nœuds issu du web Harvard |

---

## Format du fichier graphe

```
N M
i j val
i j
...
```
- Première ligne : nombre de nœuds N et d'arêtes M
- Lignes suivantes : arête de i vers j (avec poids optionnel)
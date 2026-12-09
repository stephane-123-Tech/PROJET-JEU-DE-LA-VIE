# Jeu de la vie (C++ / SFML)

Implémentation orientée objet du jeu de la vie de Conway, réalisée dans le cadre du projet de POO.
Le programme lit un état initial dans un fichier, puis fait évoluer la grille soit dans une
fenêtre graphique (SFML), soit dans le terminal.

## Prérequis

- Un compilateur C++17 (`g++`) et `make`
- **SFML 3.x** (uniquement pour le mode graphique). L'API de SFML 3 diffère de SFML 2
  (par exemple `pollEvent()` renvoie un `std::optional`), le code ne compile pas avec SFML 2.

Les tests unitaires et le mode console n'ont pas besoin de SFML.

## Compilation

```
make          # compile le programme principal : ./jeuDeLaVie
make test     # compile et lance les tests unitaires
make clean    # supprime les fichiers objets
make fclean   # supprime aussi les exécutables
make re       # recompile tout
```

## Utilisation

```
./jeuDeLaVie <fichier> [options]
```

Sans option de mode, un **menu** s'affiche au démarrage :

```
Jeu de la vie - choisissez le mode :
  1. Graphique (fenetre SFML)
  2. Console : animation et fichiers de sortie
  3. Console interactif (jouer au clavier)
```

| Option          | Effet                                                                          |
|-----------------|--------------------------------------------------------------------------------|
| `--graphique`   | lance directement le mode graphique                                            |
| `--console N`   | lance directement le mode console pour N itérations                            |
| `--jouer`       | lance directement le mode console interactif                                   |
| `--max N`       | mode graphique : la simulation s'arrête après N itérations                     |
| `--delai MS`    | mode console : pause entre deux itérations (200 ms par défaut, 0 = sans pause) |
| `--silencieux`  | mode console : pas d'affichage, uniquement les fichiers de sortie              |
| `--torique`     | grille torique : les bords sont voisins entre eux                              |
| `--obstacles`   | ajoute des obstacles aléatoires (environ 1 cellule sur 50)                     |
| `--highlife`    | règle HighLife (B36/S23) au lieu de la règle de Conway (B3/S23)                |

Exemples :

```
./jeuDeLaVie exemple.txt
./jeuDeLaVie exemple.txt --graphique --torique
./jeuDeLaVie exemple.txt --console 50
./jeuDeLaVie exemple.txt --console 50 --silencieux
./jeuDeLaVie exemple.txt --jouer --highlife
```

## Format du fichier d'entrée

La première ligne donne `lignes colonnes`, suivie de la matrice des états :

```
5 10
0 0 1 0 0 0 0 0 0 0
0 0 0 1 0 0 0 0 0 0
0 1 1 1 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0
```

| Valeur | Signification                                  |
|--------|------------------------------------------------|
| `0`    | cellule morte                                  |
| `1`    | cellule vivante                                |
| `2`    | obstacle mort (extension)                      |
| `3`    | obstacle vivant (extension)                    |

Un obstacle ne change jamais d'état, mais il compte comme voisin selon son état.
Un fichier invalide (valeur interdite, valeurs manquantes ou en trop, dimensions incorrectes)
est refusé avec un message d'erreur.

## Les trois modes

### Mode graphique

La simulation démarre au lancement. Le titre de la fenêtre indique l'itération et l'état.

| Entrée            | Action                                        |
|-------------------|-----------------------------------------------|
| Espace            | pause / reprise                               |
| `N`               | génération suivante (une seule)               |
| `R`               | vider la grille                               |
| `A`               | remplir la grille au hasard                   |
| Haut / Bas        | accélérer / ralentir                          |
| Clic gauche       | faire naître une cellule                      |
| Clic droit        | faire mourir une cellule                      |

Noir : cellule vivante. Blanc : cellule morte. Rouge foncé : obstacle vivant.
Rouge clair : obstacle mort. La simulation se met en pause quand l'automate n'évolue plus
ou quand `--max` est atteint.

### Mode console (animation)

Affiche la grille dans le terminal génération après génération et écrit chaque itération
dans le dossier `<nom_du_fichier_dentree>_out` (par exemple `exemple_out/iteration_1.txt`),
au même format que le fichier d'entrée (`0` / `1`). Le programme s'arrête après N itérations
ou dès que l'automate n'évolue plus.

Symboles : `O` vivante, `.` morte, `#` obstacle vivant, `x` obstacle mort.

### Mode console interactif

La grille s'affiche avec ses numéros de lignes et de colonnes, puis on tape une commande :

| Commande          | Effet                                           |
|-------------------|-------------------------------------------------|
| Entrée            | génération suivante                             |
| `a`               | grille aléatoire                                |
| `r`               | grille vide                                     |
| `ligne colonne`   | change l'état d'une cellule (ex. `3 5`)         |
| `q`               | quitter                                         |

Ce mode n'écrit pas de fichiers de sortie.

## Architecture

| Rôle                  | Classes                                                                        |
|-----------------------|--------------------------------------------------------------------------------|
| Cellules              | `Cellule` (abstraite), `CelluleJeu`, `CelluleObstacle`, `Voisinage`            |
| États                 | `Etat` (abstraite), `EtatVivant`, `EtatMort` (patron État)                     |
| Règles                | `Regle` (abstraite), `RegleConway`, `RegleHighLife`                            |
| Logique du jeu        | `Grille`, `Simulation`                                                         |
| Actions (patron Command) | `Action` (abstraite), `ActionDemarrer`, `ActionPause`, `ActionReset`, `ActionAleatoire`, `ActionGenerationSuivante`, `ActionAccelerer`, `ActionRalentir` |
| Fichiers              | `ChargeurGrille` (lecture), `ExporteurGrille` (écriture)                       |
| Modes d'exécution     | `Mode` (abstraite), `ModeGraphique`, `ModeConsole`, `ModeConsoleInteractif`    |
| Affichage             | `VueSFML`, `VueConsole`                                                        |
| Tests                 | `TesteurGrille`, `tests.cpp`                                                   |
| Point d'entrée        | `main.cpp` (lecture des options, menu, création des objets)                    |

Principes appliqués :

- **Séparation logique / interface** : `Grille`, `Simulation` et les cellules ne connaissent
  ni SFML ni le terminal. Seules `VueSFML` et `ModeGraphique` utilisent SFML, et les vues
  ne font que lire la grille.
- **Polymorphisme** : cellules (jeu ou obstacle), états (vivant ou mort), règles et modes
  se choisissent à l'exécution. Ajouter une règle ne demande qu'une nouvelle classe fille de `Regle`.
- **Patron Command** : chaque touche déclenche un objet `Action` appliqué à la `Simulation`.
- **Calcul en deux phases** : toutes les cellules calculent leur état suivant, puis toutes
  l'appliquent, pour ne pas mélanger deux générations.

Les diagrammes UML (classes, activité, séquence) sont fournis à part, au format Mermaid.

## Tests unitaires

`make test` lance `TesteurGrille::lancerTousLesTests()`. La fonction
`TesteurGrille::verifier(initiale, attendue, nbIterations)` fait évoluer une grille et la compare
à la grille attendue. Les tests couvrent notamment : clignotant, bloc, planeur, grille torique et
non torique, obstacles vivants et morts, règle HighLife et refus d'un fichier incomplet.

## Choix et limites

- La règle de base est celle de Conway, sans tore ni obstacles. Ces deux extensions sont
  optionnelles (`--torique`, valeurs `2`/`3` dans le fichier ou `--obstacles`).
- Dans les fichiers de sortie, un obstacle vivant est écrit `1` et un obstacle mort `0`.
- Le format `2`/`3` pour les obstacles est une extension du format imposé.
- La détection de l'arrêt repère seulement une grille qui ne change plus, pas les oscillateurs.
- Dimensions maximales d'un fichier : 2000 × 2000.

## Auteurs
Stéphane & Maelys.

#ifndef GRILLE_H
#define GRILLE_H

#include <vector>
#include "cellule.h"

class CelluleJeu;
class Regle;

class Grille
{
private:

    int nbLignes;
    int nbColonnes;

    Regle* regle;

    // Vrai : les bords sont voisins entre eux (tore). Faux : les bords sont de vrais bords.
    bool torique;

    std::vector<
        std::vector<Cellule*>
    > cellules;

    // La grille possede ses cellules : on interdit la copie
    Grille(const Grille&) = delete;
    Grille& operator=(const Grille&) = delete;

public:

    Grille(
        int lignes,
        int colonnes,
        Regle* regle,
        bool torique = false
    );

    ~Grille();

    void creerCellules();

    void initialiserAleatoire();

    void vider();

    // Recalcule le voisinage de toutes les cellules du jeu
    void lierVoisins();

    // Remplace une cellule par un obstacle.
    // Appeler lierVoisins() ensuite (les anciens voisinages pointent vers l'ancienne cellule).
    void remplacerParObstacle(
        int ligne,
        int colonne,
        bool vivant
    );

    // Transforme environ 1 cellule sur "unSur" en obstacle vivant, puis relie les voisins
    void ajouterObstaclesAleatoires(int unSur);

    // Calcule puis applique la generation suivante.
    // Renvoie vrai si au moins une cellule a change d'etat.
    bool prochaineGeneration();

    Cellule*
    obtenirCellule(
        int ligne,
        int colonne
    ) const;

    // Compare les etats vivant / mort de deux grilles
    bool estEgale(const Grille& autre) const;

    std::vector<
        std::vector<Cellule*>
    >& getCellules();

    int getNbLignes() const;

    int getNbColonnes() const;

    bool estTorique() const;
};

#endif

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

    std::vector<
        std::vector<Cellule*>
    > cellules;

    Regle* regle;

public:

    Grille(
        int lignes,
        int colonnes,
        Regle* regle
    );

    ~Grille();

    void creerCellules();

    void initialiserAleatoire();

    void vider();

    void lierVoisins();

    void prochaineGeneration();

    Cellule*
    obtenirCellule(
        int ligne,
        int colonne
    );

    std::vector<
        std::vector<Cellule*>
    >& getCellules();

    int getNbLignes() const;

    int getNbColonnes() const;
};

#endif
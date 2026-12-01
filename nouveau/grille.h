#ifndef GRILLE_H
#define GRILLE_H

#include <vector>

class CelluleJeu;
class Regle;

class Grille
{
private:

    int nbLignes;
    int nbColonnes;

    std::vector<
        std::vector<CelluleJeu*>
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

    void lierVoisins();

    void prochaineGeneration();

    CelluleJeu*
    obtenirCellule(
        int ligne,
        int colonne
    );

    std::vector<
        std::vector<CelluleJeu*>
    >& getCellules();

    int getNbLignes() const;

    int getNbColonnes() const;
};

#endif
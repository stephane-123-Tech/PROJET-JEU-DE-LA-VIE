#ifndef GRILLE_H
#define GRILLE_H

#include <vector>
#include "cellulejeu.h"

class grille
{
private:
    int nbLignes;
    int nbColonnes;
    int generation;

    std::vector<std::vector<cellulejeu>> cellules;

public:
    grille(int lignes, int colonnes);

    void CreerCellules();

    void LierVoisins();

    void Afficher();

    void ProchaineGeneration();

    std::vector<std::vector<cellulejeu>>& getCellules();

    int getNbLignes() const;
    int getNbColonnes() const;
};

#endif
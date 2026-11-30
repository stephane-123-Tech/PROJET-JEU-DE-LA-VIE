#ifndef CELLULEJEU_H
#define CELLULEJEU_H

#include "cellules.h"
#include <vector>

class cellulejeu : public cellule
{
private:

    std::vector<cellulejeu*> voisins;
    bool etatSuivant;

public:

    cellulejeu(
        int x,
        int y,
        bool etat = false);

    void ajouterVoisin(
        cellulejeu* voisin);

    int compterVoisinsVivants();

    void calculerEtatSuivant();

    void appliquerEtatSuivant();
};

#endif
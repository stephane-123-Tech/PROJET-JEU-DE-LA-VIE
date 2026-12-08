#ifndef CELLULEOBSTACLE_H
#define CELLULEOBSTACLE_H

#include "cellule.h"

class CelluleObstacle : public Cellule
{
public:

    CelluleObstacle(
        int x,
        int y,
        bool etatInitial
    );

    void calculerEtatSuivant() override;

    void appliquerEtatSuivant() override;
};

#endif
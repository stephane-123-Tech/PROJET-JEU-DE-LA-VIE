#ifndef CELLULEOBSTACLE_H
#define CELLULEOBSTACLE_H

#include "cellule.h"

// Cellule dont l'etat (vivant ou mort) ne change jamais.
// Elle compte quand meme comme voisine des cellules du jeu.
class CelluleObstacle : public Cellule
{
public:

    CelluleObstacle(
        int x,
        int y,
        bool etatInitial
    );

    bool estObstacle() const override;

    void naitre() override;

    void mourir() override;

    void calculerEtatSuivant() override;

    void appliquerEtatSuivant() override;
};

#endif

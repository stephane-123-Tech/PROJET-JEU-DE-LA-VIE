#ifndef CELLULEJEU_H
#define CELLULEJEU_H

#include "cellule.h"
#include "voisinage.h"

class Regle;

class CelluleJeu : public Cellule
{
private:

    Voisinage voisinage;

    Regle* regle;

public:

    CelluleJeu(
        int x,
        int y,
        Regle* regle);

    Voisinage&
    getVoisinage();

    int
    compterVoisinsVivants() const;

    void
    setEtatSuivant(
        bool etat);

    void
    calculerEtatSuivant()
    override;

    void
    appliquerEtatSuivant()
    override;
};

#endif

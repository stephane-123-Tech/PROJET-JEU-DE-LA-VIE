#ifndef CELLULE_H
#define CELLULE_H

#include "etat.h"

class Cellule
{
protected:
    int x;
    int y;

    const Etat* etat;
    const Etat* etatSuivant;

    // Convertit un booleen en etat (vivant / mort)
    static const Etat* versEtat(bool vivante);

public:
    Cellule(int x, int y, bool vivante = false);

    virtual ~Cellule() = default;

    bool estVivante() const;

    // Vrai si l'etat suivant calcule differe de l'etat courant
    bool aChange() const;

    virtual bool estObstacle() const;

    virtual void naitre();

    virtual void mourir();

    virtual void calculerEtatSuivant() = 0;

    virtual void appliquerEtatSuivant() = 0;
};

#endif

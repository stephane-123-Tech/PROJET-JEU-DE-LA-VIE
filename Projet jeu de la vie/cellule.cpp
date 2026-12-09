#include "cellule.h"
#include "etatvivant.h"
#include "etatmort.h"

const Etat* Cellule::versEtat(bool vivante)
{
    if(vivante)
    {
        return &EtatVivant::instance();
    }

    return &EtatMort::instance();
}

Cellule::Cellule(int x, int y, bool vivante)
    : x(x),
      y(y),
      etat(versEtat(vivante)),
      etatSuivant(versEtat(vivante))
{
}

bool Cellule::estVivante() const
{
    return etat->estVivant();
}

bool Cellule::aChange() const
{
    return etat != etatSuivant;
}

bool Cellule::estObstacle() const
{
    return false;
}

// naitre() et mourir() modifient les deux etats pour rester coherents
void Cellule::naitre()
{
    etat = versEtat(true);
    etatSuivant = etat;
}

void Cellule::mourir()
{
    etat = versEtat(false);
    etatSuivant = etat;
}

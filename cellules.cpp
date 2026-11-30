#include "cellules.h"

cellule::cellule(
    int x,
    int y,
    bool etat)
    :
     etat(etat),
     x(x),
     y(y)
{
}

bool cellule::vivant() const
{
    return etat;
}

void cellule::naitre()
{
    etat = true;
}

void cellule::mourir()
{
    etat = false;
}
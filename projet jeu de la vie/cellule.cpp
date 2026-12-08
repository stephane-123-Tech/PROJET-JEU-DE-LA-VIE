#include "cellule.h"

Cellule::Cellule(int x, int y)
    : x(x),
      y(y),
      etat(false),
      etatSuivant(false)
{
}

bool Cellule::estVivante() const
{
    return etat;
}

void Cellule::naitre()
{
    etat = true;
}

void Cellule::mourir()
{
    etat = false;
}
#include "celluleobstacle.h"

CelluleObstacle::CelluleObstacle(
    int x,
    int y,
    bool etatInitial)
    : Cellule(x,y)
{
    etat = etatInitial;
    etatSuivant = etatInitial;
}

void CelluleObstacle::
calculerEtatSuivant()
{
    // Ne change jamais
}

void CelluleObstacle::
appliquerEtatSuivant()
{
    // Ne change jamais
}
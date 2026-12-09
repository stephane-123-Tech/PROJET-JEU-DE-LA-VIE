#include "celluleobstacle.h"

CelluleObstacle::CelluleObstacle(
    int x,
    int y,
    bool etatInitial)
    : Cellule(x, y, etatInitial)
{
}

bool CelluleObstacle::estObstacle() const
{
    return true;
}

void CelluleObstacle::naitre()
{
    // Ne change jamais
}

void CelluleObstacle::mourir()
{
    // Ne change jamais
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

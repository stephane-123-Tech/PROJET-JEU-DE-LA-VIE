#include "regleconway.h"
#include "cellulejeu.h"

bool RegleConway::calculerEtat(
    CelluleJeu* cellule)
{
    int voisinsVivants =
        cellule->compterVoisinsVivants();

    if(cellule->estVivante())
    {
        return voisinsVivants == 2
            || voisinsVivants == 3;
    }

    return voisinsVivants == 3;
}
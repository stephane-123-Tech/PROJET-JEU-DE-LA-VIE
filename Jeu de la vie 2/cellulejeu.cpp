#include "cellulejeu.h"
#include "regle.h"

CelluleJeu::CelluleJeu(
    int x,
    int y,
    Regle* regle)
    : Cellule(x,y),
      regle(regle)
{
}

Voisinage&
CelluleJeu::getVoisinage()
{
    return voisinage;
}

int CelluleJeu::compterVoisinsVivants() const
{
    return voisinage
           .compterVoisinsVivants();
}

void CelluleJeu::setEtatSuivant(
    bool vivante)
{
    etatSuivant = versEtat(vivante);
}

void CelluleJeu::calculerEtatSuivant()
{
    etatSuivant =
        versEtat(regle->calculerEtat(this));
}

void CelluleJeu::appliquerEtatSuivant()
{
    etat = etatSuivant;
}

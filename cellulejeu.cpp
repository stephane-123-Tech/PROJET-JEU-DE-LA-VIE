#include "cellulejeu.h"

cellulejeu::cellulejeu(
    int x,
    int y,
    bool etat)
    :
    cellule(x,y,etat),
    etatSuivant(false)
{
}

void cellulejeu::ajouterVoisin(
    cellulejeu* voisin)
{
    voisins.push_back(voisin);
}

int cellulejeu::compterVoisinsVivants()
{
    int compteur = 0;

    for(auto voisin : voisins)
    {
        if(voisin->vivant())
        {
            compteur++;
        }
    }

    return compteur;
}

void cellulejeu::calculerEtatSuivant()
{
    int nbVoisins =
        compterVoisinsVivants();

    if(etat)
    {
        etatSuivant =
            (nbVoisins == 2 || nbVoisins == 3);
    }
    else
    {
        etatSuivant =
            (nbVoisins == 3);
    }
}

void cellulejeu::appliquerEtatSuivant()
{
    etat = etatSuivant;
}

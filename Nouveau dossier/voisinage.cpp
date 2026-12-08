#include "voisinage.h"
#include "cellulejeu.h"

#include <algorithm>

void Voisinage::ajouterVoisin(
    CelluleJeu* cellule)
{
    voisins.push_back(cellule);
}

void Voisinage::supprimerVoisin(
    CelluleJeu* cellule)
{
    voisins.erase(
        std::remove(
            voisins.begin(),
            voisins.end(),
            cellule),
        voisins.end());
}

std::vector<CelluleJeu*>
Voisinage::obtenirVoisins() const
{
    return voisins;
}

int Voisinage::obtenirNombreVoisins() const
{
    return voisins.size();
}

int Voisinage::compterVoisinsVivants() const
{
    int compteur = 0;

    for(auto voisin : voisins)
    {
        if(voisin->estVivante())
        {
            compteur++;
        }
    }

    return compteur;
}

int Voisinage::compterVoisinsMorts() const
{
    return obtenirNombreVoisins()
           - compterVoisinsVivants();
}

bool Voisinage::possedeVoisin(
    CelluleJeu* cellule) const
{
    return std::find(
               voisins.begin(),
               voisins.end(),
               cellule)
           != voisins.end();
}

void Voisinage::vider()
{
    voisins.clear();
}
#include "voisinage.h"
#include "cellule.h"

#include <algorithm>

void Voisinage::ajouterVoisin(
    Cellule* cellule)
{
    voisins.push_back(cellule);
}

void Voisinage::supprimerVoisin(
    Cellule* cellule)
{
    voisins.erase(
        std::remove(
            voisins.begin(),
            voisins.end(),
            cellule),
        voisins.end());
}

const std::vector<Cellule*>&
Voisinage::obtenirVoisins() const
{
    return voisins;
}

int Voisinage::obtenirNombreVoisins() const
{
    return static_cast<int>(voisins.size());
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
    Cellule* cellule) const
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

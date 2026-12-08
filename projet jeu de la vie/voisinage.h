#ifndef VOISINAGE_H
#define VOISINAGE_H

#include <vector>

class CelluleJeu;

class Voisinage
{
private:

    std::vector<CelluleJeu*> voisins;

public:

    void ajouterVoisin(
        CelluleJeu* cellule
    );

    void supprimerVoisin(
        CelluleJeu* cellule
    );

    std::vector<CelluleJeu*> obtenirVoisins() const;

    int obtenirNombreVoisins() const;

    int compterVoisinsVivants() const;

    int compterVoisinsMorts() const;

    bool possedeVoisin(
        CelluleJeu* cellule
    ) const;

    void vider();
};

#endif
#ifndef VOISINAGE_H
#define VOISINAGE_H

#include <vector>

class Cellule;

class Voisinage
{
private:

    std::vector<Cellule*> voisins;

public:

    void ajouterVoisin(
        Cellule* cellule
    );

    void supprimerVoisin(
        Cellule* cellule
    );

    const std::vector<Cellule*>& obtenirVoisins() const;

    int obtenirNombreVoisins() const;

    int compterVoisinsVivants() const;

    int compterVoisinsMorts() const;

    bool possedeVoisin(
        Cellule* cellule
    ) const;

    void vider();
};

#endif

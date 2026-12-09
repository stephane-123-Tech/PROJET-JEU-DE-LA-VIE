#ifndef CHARGEURGRILLE_H
#define CHARGEURGRILLE_H

#include <istream>
#include <memory>
#include <string>

#include "grille.h"

class Regle;

// Construit une Grille a partir d'un fichier (ou d'un flux).
// Format : "lignes colonnes" puis une matrice de valeurs :
//   0 = cellule morte, 1 = cellule vivante,
//   2 = obstacle mort, 3 = obstacle vivant (extension)
class ChargeurGrille
{
public:

    static std::unique_ptr<Grille> charger(
        const std::string& chemin,
        Regle* regle,
        bool torique = false
    );

    static std::unique_ptr<Grille> depuisFlux(
        std::istream& flux,
        Regle* regle,
        bool torique = false
    );
};

#endif

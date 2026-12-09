#include "chargeurgrille.h"

#include <fstream>
#include <stdexcept>
#include <vector>

namespace
{
    const int DIMENSION_MAX = 2000;
}

std::unique_ptr<Grille> ChargeurGrille::charger(
    const std::string& chemin,
    Regle* regle,
    bool torique)
{
    std::ifstream fichier(chemin);

    if(!fichier)
    {
        throw std::runtime_error(
            "Impossible d'ouvrir le fichier : " + chemin);
    }

    return depuisFlux(fichier, regle, torique);
}

std::unique_ptr<Grille> ChargeurGrille::depuisFlux(
    std::istream& flux,
    Regle* regle,
    bool torique)
{
    int lignes = 0;
    int colonnes = 0;

    if(!(flux >> lignes >> colonnes))
    {
        throw std::runtime_error(
            "La premiere ligne doit contenir : lignes colonnes");
    }

    if(lignes <= 0 || colonnes <= 0
       || lignes > DIMENSION_MAX || colonnes > DIMENSION_MAX)
    {
        throw std::runtime_error(
            "Dimensions invalides (entre 1 et 2000 attendues)");
    }

    // On lit et on verifie tout avant de construire la grille
    std::vector<int> valeurs;
    valeurs.reserve(lignes * colonnes);

    for(int i = 0; i < lignes; i++)
    {
        for(int j = 0; j < colonnes; j++)
        {
            int valeur = 0;

            if(!(flux >> valeur))
            {
                throw std::runtime_error(
                    "Valeur manquante ou invalide (ligne "
                    + std::to_string(i + 1)
                    + ", colonne "
                    + std::to_string(j + 1) + ")");
            }

            if(valeur < 0 || valeur > 3)
            {
                throw std::runtime_error(
                    "Valeur interdite "
                    + std::to_string(valeur)
                    + " (ligne "
                    + std::to_string(i + 1)
                    + ", colonne "
                    + std::to_string(j + 1)
                    + ") : 0, 1, 2 ou 3 attendu");
            }

            valeurs.push_back(valeur);
        }
    }

    std::string reste;

    if(flux >> reste)
    {
        throw std::runtime_error(
            "Le fichier contient plus de valeurs que la taille annoncee");
    }

    auto grille = std::make_unique<Grille>(
        lignes, colonnes, regle, torique);

    bool obstacles = false;

    for(int i = 0; i < lignes; i++)
    {
        for(int j = 0; j < colonnes; j++)
        {
            int valeur = valeurs[i * colonnes + j];

            if(valeur >= 2)
            {
                grille->remplacerParObstacle(i, j, valeur == 3);
                obstacles = true;
            }
            else if(valeur == 1)
            {
                grille->obtenirCellule(i, j)->naitre();
            }
        }
    }

    if(obstacles)
    {
        grille->lierVoisins();
    }

    return grille;
}

#include "exporteurgrille.h"
#include "grille.h"

#include <filesystem>
#include <fstream>
#include <stdexcept>

void ExporteurGrille::exporter(
    const Grille& grille,
    const std::string& chemin)
{
    std::ofstream fichier(chemin);

    if(!fichier)
    {
        throw std::runtime_error(
            "Impossible d'ecrire le fichier : " + chemin);
    }

    fichier << grille.getNbLignes()
            << ' '
            << grille.getNbColonnes()
            << '\n';

    for(int i = 0; i < grille.getNbLignes(); i++)
    {
        for(int j = 0; j < grille.getNbColonnes(); j++)
        {
            if(j > 0)
            {
                fichier << ' ';
            }

            fichier << (grille.obtenirCellule(i, j)->estVivante()
                        ? 1 : 0);
        }

        fichier << '\n';
    }
}

std::string ExporteurGrille::creerDossierSortie(
    const std::string& fichierEntree)
{
    namespace fs = std::filesystem;

    fs::path entree(fichierEntree);

    fs::path dossier =
        entree.parent_path()
        / (entree.stem().string() + "_out");

    fs::create_directories(dossier);

    return dossier.string();
}

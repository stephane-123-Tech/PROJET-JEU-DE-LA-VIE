#ifndef EXPORTEURGRILLE_H
#define EXPORTEURGRILLE_H

#include <string>

class Grille;

// Ecrit l'etat d'une grille dans un fichier (meme format que l'entree : 0 / 1)
class ExporteurGrille
{
public:

    static void exporter(
        const Grille& grille,
        const std::string& chemin
    );

    // Cree (si besoin) le dossier <nom_du_fichier_dentree>_out et renvoie son chemin
    static std::string creerDossierSortie(
        const std::string& fichierEntree
    );
};

#endif

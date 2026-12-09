#ifndef MODECONSOLE_H
#define MODECONSOLE_H

#include <string>

#include "mode.h"
#include "vueconsole.h"

class Simulation;

// Calcule les n premieres iterations, les affiche dans le terminal (animation)
// et les ecrit dans <nom_du_fichier_dentree>_out/iteration_<k>.txt
class ModeConsole : public Mode
{
private:

    Simulation& simulation;

    VueConsole vue;

    std::string fichierEntree;

    int nbIterations;

    // Si vrai : pas d'affichage, uniquement les fichiers
    bool silencieux;

    // Pause entre deux generations affichees (en millisecondes)
    int delaiMs;

    void attendre() const;

public:

    ModeConsole(
        Simulation& simulation,
        const std::string& fichierEntree,
        int nbIterations,
        bool silencieux = false,
        int delaiMs = 200
    );

    void executer() override;
};

#endif

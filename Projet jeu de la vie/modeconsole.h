#ifndef MODECONSOLE_H
#define MODECONSOLE_H

#include <string>

#include "mode.h"

class Simulation;

// Calcule les n premieres iterations et ecrit chacune dans
// <nom_du_fichier_dentree>_out/iteration_<k>.txt
class ModeConsole : public Mode
{
private:

    Simulation& simulation;

    std::string fichierEntree;

    int nbIterations;

public:

    ModeConsole(
        Simulation& simulation,
        const std::string& fichierEntree,
        int nbIterations
    );

    void executer() override;
};

#endif

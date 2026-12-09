#include "modeconsole.h"
#include "simulation.h"
#include "grille.h"
#include "exporteurgrille.h"

#include <filesystem>
#include <iostream>

ModeConsole::ModeConsole(
    Simulation& simulation,
    const std::string& fichierEntree,
    int nbIterations)
    : simulation(simulation),
      fichierEntree(fichierEntree),
      nbIterations(nbIterations)
{
}

void ModeConsole::executer()
{
    namespace fs = std::filesystem;

    std::string dossier =
        ExporteurGrille::creerDossierSortie(fichierEntree);

    simulation.setIterationMax(nbIterations);

    // Arret : nombre d'iterations atteint ou automate stable
    while(!simulation.estTerminee())
    {
        simulation.generationSuivante();

        fs::path fichier =
            fs::path(dossier)
            / ("iteration_"
               + std::to_string(simulation.getIteration())
               + ".txt");

        ExporteurGrille::exporter(
            *simulation.getGrille(),
            fichier.string());
    }

    std::cout << simulation.getIteration()
              << " iteration(s) ecrite(s) dans "
              << dossier;

    if(simulation.estStable())
    {
        std::cout << " (l'automate n'evolue plus)";
    }

    std::cout << std::endl;
}

#include "modeconsole.h"
#include "simulation.h"
#include "grille.h"
#include "exporteurgrille.h"

#include <chrono>
#include <filesystem>
#include <iostream>
#include <thread>

ModeConsole::ModeConsole(
    Simulation& simulation,
    const std::string& fichierEntree,
    int nbIterations,
    bool silencieux,
    int delaiMs)
    : simulation(simulation),
      vue(false),
      fichierEntree(fichierEntree),
      nbIterations(nbIterations),
      silencieux(silencieux),
      delaiMs(delaiMs)
{
}

void ModeConsole::attendre() const
{
    if(delaiMs > 0)
    {
        std::this_thread::sleep_for(
            std::chrono::milliseconds(delaiMs));
    }
}

void ModeConsole::executer()
{
    namespace fs = std::filesystem;

    std::string dossier =
        ExporteurGrille::creerDossierSortie(fichierEntree);

    simulation.setIterationMax(nbIterations);

    if(!silencieux)
    {
        vue.afficher(*simulation.getGrille(), 0);
        attendre();
    }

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

        if(!silencieux)
        {
            vue.afficher(
                *simulation.getGrille(),
                simulation.getIteration());

            attendre();
        }
    }

    std::cout << "\n"
              << simulation.getIteration()
              << " iteration(s) ecrite(s) dans "
              << dossier;

    if(simulation.estStable())
    {
        std::cout << " (l'automate n'evolue plus)";
    }

    std::cout << std::endl;
}

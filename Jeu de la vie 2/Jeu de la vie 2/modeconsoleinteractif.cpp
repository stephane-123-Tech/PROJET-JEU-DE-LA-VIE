#include "modeconsoleinteractif.h"
#include "simulation.h"
#include "grille.h"
#include "cellule.h"

#include <iostream>
#include <sstream>
#include <string>

ModeConsoleInteractif::ModeConsoleInteractif(Simulation& simulation)
    : simulation(simulation),
      vue(true)
{
}

std::string ModeConsoleInteractif::basculerCellule(
    int ligne,
    int colonne)
{
    Grille* grille = simulation.getGrille();

    if(ligne < 0 || ligne >= grille->getNbLignes()
       || colonne < 0 || colonne >= grille->getNbColonnes())
    {
        return "Coordonnees en dehors de la grille.";
    }

    Cellule* cellule = grille->obtenirCellule(ligne, colonne);

    if(cellule->estObstacle())
    {
        return "Cette cellule est un obstacle : elle ne change pas.";
    }

    simulation.modifierCellule(ligne, colonne, !cellule->estVivante());

    return "";
}

void ModeConsoleInteractif::executer()
{
    std::string message;
    bool continuer = true;

    while(continuer)
    {
        vue.afficher(*simulation.getGrille(), simulation.getIteration());

        if(!message.empty())
        {
            std::cout << "\n" << message << "\n";
        }

        std::cout << "\n[Entree] suivante | a : aleatoire | r : reset"
                  << " | ligne colonne : changer une cellule | q : quitter\n> "
                  << std::flush;

        std::string saisie;

        // Fin du flux (Ctrl+D) : on quitte proprement
        if(!std::getline(std::cin, saisie))
        {
            break;
        }

        message.clear();

        if(saisie.empty())
        {
            suivante.executer(&simulation);

            if(simulation.estStable())
            {
                message = "L'automate n'evolue plus.";
            }
        }
        else if(saisie == "q" || saisie == "Q")
        {
            continuer = false;
        }
        else if(saisie == "a" || saisie == "A")
        {
            aleatoire.executer(&simulation);
        }
        else if(saisie == "r" || saisie == "R")
        {
            reset.executer(&simulation);
        }
        else
        {
            std::istringstream flux(saisie);
            int ligne = 0;
            int colonne = 0;
            std::string reste;

            if(flux >> ligne >> colonne && !(flux >> reste))
            {
                message = basculerCellule(ligne, colonne);
            }
            else
            {
                message = "Commande inconnue.";
            }
        }
    }
}

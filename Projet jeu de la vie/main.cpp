#include "regleconway.h"
#include "reglehighlife.h"
#include "grille.h"
#include "simulation.h"
#include "chargeurgrille.h"
#include "mode.h"
#include "modeconsole.h"
#include "modegraphique.h"

#include <cstdlib>
#include <ctime>
#include <exception>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

namespace
{
    struct Options
    {
        std::string fichier;
        bool console = false;
        int nbIterations = 0;
        int iterationMax = 0;
        bool torique = false;
        bool obstacles = false;
        bool highlife = false;
    };

    void afficherUsage()
    {
        std::cerr
            << "Usage : ./jeuDeLaVie <fichier> [options]\n"
            << "  --console N   mode console : ecrit N iterations dans <fichier>_out\n"
            << "  --max N       mode graphique : s'arrete apres N iterations\n"
            << "  --torique     grille torique (les bords sont voisins)\n"
            << "  --obstacles   ajoute des obstacles aleatoires\n"
            << "  --highlife    regle HighLife au lieu de Conway\n";
    }

    int lireEntier(
        const std::string& texte,
        const std::string& option)
    {
        try
        {
            return std::stoi(texte);
        }
        catch(const std::exception&)
        {
            throw std::runtime_error(
                "L'option " + option + " attend un nombre entier positif");
        }
    }

    Options lireOptions(int argc, char* argv[])
    {
        Options options;

        for(int i = 1; i < argc; i++)
        {
            std::string argument = argv[i];

            if(argument == "--console" || argument == "--max")
            {
                if(i + 1 >= argc)
                {
                    throw std::runtime_error(
                        "L'option " + argument + " attend un nombre");
                }

                int valeur = lireEntier(argv[++i], argument);

                if(valeur <= 0)
                {
                    throw std::runtime_error(
                        "L'option " + argument + " attend un nombre positif");
                }

                if(argument == "--console")
                {
                    options.console = true;
                    options.nbIterations = valeur;
                }
                else
                {
                    options.iterationMax = valeur;
                }
            }
            else if(argument == "--torique")
            {
                options.torique = true;
            }
            else if(argument == "--obstacles")
            {
                options.obstacles = true;
            }
            else if(argument == "--highlife")
            {
                options.highlife = true;
            }
            else if(argument.rfind("--", 0) == 0)
            {
                throw std::runtime_error("Option inconnue : " + argument);
            }
            else if(options.fichier.empty())
            {
                options.fichier = argument;
            }
            else
            {
                throw std::runtime_error(
                    "Un seul fichier d'entree est attendu");
            }
        }

        if(options.fichier.empty())
        {
            throw std::runtime_error("Aucun fichier d'entree fourni");
        }

        return options;
    }
}

int main(int argc, char* argv[])
{
    Options options;

    try
    {
        options = lireOptions(argc, argv);
    }
    catch(const std::exception& erreur)
    {
        std::cerr << "Erreur : " << erreur.what() << "\n";
        afficherUsage();
        return 1;
    }

    try
    {
        std::srand(static_cast<unsigned int>(std::time(nullptr)));

        RegleConway conway;
        RegleHighLife highlife;

        Regle* regle = &conway;

        if(options.highlife)
        {
            regle = &highlife;
        }

        std::unique_ptr<Grille> grille =
            ChargeurGrille::charger(
                options.fichier,
                regle,
                options.torique);

        if(options.obstacles)
        {
            grille->ajouterObstaclesAleatoires(50);
        }

        Simulation simulation(grille.get());

        std::unique_ptr<Mode> mode;

        if(options.console)
        {
            mode = std::make_unique<ModeConsole>(
                simulation,
                options.fichier,
                options.nbIterations);
        }
        else
        {
            simulation.setIterationMax(options.iterationMax);

            mode = std::make_unique<ModeGraphique>(simulation);
        }

        mode->executer();
    }
    catch(const std::exception& erreur)
    {
        std::cerr << "Erreur : " << erreur.what() << "\n";
        return 1;
    }

    return 0;
}

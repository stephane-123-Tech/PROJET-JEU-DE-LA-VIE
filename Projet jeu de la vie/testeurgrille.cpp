#include "testeurgrille.h"
#include "grille.h"
#include "simulation.h"
#include "chargeurgrille.h"
#include "regleconway.h"
#include "reglehighlife.h"

#include <iostream>
#include <sstream>
#include <string>

bool TesteurGrille::verifier(
    Grille& initiale,
    const Grille& attendue,
    int nbIterations)
{
    Simulation simulation(&initiale);

    for(int i = 0; i < nbIterations; i++)
    {
        simulation.generationSuivante();
    }

    return initiale.estEgale(attendue);
}

namespace
{
    // Construit les deux grilles depuis du texte, lance verifier() et affiche le resultat
    bool tester(
        const std::string& nom,
        const std::string& initial,
        const std::string& attendu,
        int nbIterations,
        Regle* regle,
        bool torique)
    {
        std::istringstream fluxInitial(initial);
        std::istringstream fluxAttendu(attendu);

        auto grilleInitiale =
            ChargeurGrille::depuisFlux(fluxInitial, regle, torique);

        auto grilleAttendue =
            ChargeurGrille::depuisFlux(fluxAttendu, regle, torique);

        bool ok = TesteurGrille::verifier(
            *grilleInitiale, *grilleAttendue, nbIterations);

        std::cout << (ok ? "[OK]    " : "[ECHEC] ") << nom << std::endl;

        return ok;
    }
}

int TesteurGrille::lancerTousLesTests()
{
    RegleConway conway;
    RegleHighLife highlife;

    int echecs = 0;

    auto compter = [&echecs](bool ok)
    {
        if(!ok)
        {
            echecs++;
        }
    };

    const std::string clignotant =
        "5 5\n"
        "0 0 0 0 0\n"
        "0 0 1 0 0\n"
        "0 0 1 0 0\n"
        "0 0 1 0 0\n"
        "0 0 0 0 0\n";

    const std::string clignotantHorizontal =
        "5 5\n"
        "0 0 0 0 0\n"
        "0 0 0 0 0\n"
        "0 1 1 1 0\n"
        "0 0 0 0 0\n"
        "0 0 0 0 0\n";

    compter(tester("clignotant : 1 iteration",
        clignotant, clignotantHorizontal, 1, &conway, false));

    compter(tester("clignotant : 2 iterations (periode 2)",
        clignotant, clignotant, 2, &conway, false));

    compter(tester("bloc : stable apres 5 iterations",
        "4 4\n0 0 0 0\n0 1 1 0\n0 1 1 0\n0 0 0 0\n",
        "4 4\n0 0 0 0\n0 1 1 0\n0 1 1 0\n0 0 0 0\n",
        5, &conway, false));

    compter(tester("planeur : decale d'une case apres 4 iterations",
        "6 6\n0 1 0 0 0 0\n0 0 1 0 0 0\n1 1 1 0 0 0\n"
        "0 0 0 0 0 0\n0 0 0 0 0 0\n0 0 0 0 0 0\n",
        "6 6\n0 0 0 0 0 0\n0 0 1 0 0 0\n0 0 0 1 0 0\n"
        "0 1 1 1 0 0\n0 0 0 0 0 0\n0 0 0 0 0 0\n",
        4, &conway, false));

    compter(tester("grille non torique 3x3 : le clignotant tourne",
        "3 3\n0 0 0\n1 1 1\n0 0 0\n",
        "3 3\n0 1 0\n0 1 0\n0 1 0\n",
        1, &conway, false));

    compter(tester("grille torique 3x3 : tout devient vivant",
        "3 3\n0 0 0\n1 1 1\n0 0 0\n",
        "3 3\n1 1 1\n1 1 1\n1 1 1\n",
        1, &conway, true));

    compter(tester("planeur torique 5x5 : revient apres 20 iterations",
        "5 5\n0 1 0 0 0\n0 0 1 0 0\n1 1 1 0 0\n0 0 0 0 0\n0 0 0 0 0\n",
        "5 5\n0 1 0 0 0\n0 0 1 0 0\n1 1 1 0 0\n0 0 0 0 0\n0 0 0 0 0\n",
        20, &conway, true));

    compter(tester("obstacle vivant : compte comme voisin",
        "3 3\n0 3 0\n1 0 1\n0 0 0\n",
        "3 3\n0 1 0\n0 1 0\n0 0 0\n",
        1, &conway, false));

    compter(tester("obstacle mort : ne compte pas comme voisin",
        "3 3\n0 2 0\n1 0 1\n0 0 0\n",
        "3 3\n0 0 0\n0 0 0\n0 0 0\n",
        1, &conway, false));

    const std::string pourHighLife =
        "3 3\n1 1 1\n1 0 1\n1 0 0\n";

    compter(tester("HighLife : naissance avec 6 voisins",
        pourHighLife,
        "3 3\n1 0 1\n1 1 1\n0 1 0\n",
        1, &highlife, false));

    compter(tester("Conway : pas de naissance avec 6 voisins",
        pourHighLife,
        "3 3\n1 0 1\n1 0 1\n0 1 0\n",
        1, &conway, false));

    // Erreurs de fichier
    try
    {
        std::istringstream mauvais("2 2\n0 1\n0\n");
        ChargeurGrille::depuisFlux(mauvais, &conway, false);
        std::cout << "[ECHEC] fichier incomplet accepte" << std::endl;
        echecs++;
    }
    catch(const std::exception&)
    {
        std::cout << "[OK]    fichier incomplet refuse" << std::endl;
    }

    std::cout << (echecs == 0
                  ? "Tous les tests passent."
                  : "Des tests ont echoue.")
              << std::endl;

    return echecs;
}

#include "vueconsole.h"
#include "grille.h"
#include "cellule.h"

#include <iomanip>
#include <iostream>

#if defined(__unix__) || defined(__APPLE__)
#include <unistd.h>
#endif

VueConsole::VueConsole(bool avecIndices)
    : avecIndices(avecIndices),
      terminal(true)
{
#if defined(__unix__) || defined(__APPLE__)
    terminal = isatty(STDOUT_FILENO) != 0;
#endif
}

char VueConsole::symbole(const Cellule& cellule)
{
    if(cellule.estObstacle())
    {
        return cellule.estVivante() ? '#' : 'x';
    }

    return cellule.estVivante() ? 'O' : '.';
}

void VueConsole::afficher(
    const Grille& grille,
    int iteration) const
{
    // Efface l'ecran pour donner l'impression d'une animation
    if(terminal)
    {
        std::cout << "\033[H\033[2J";
    }

    std::cout << "Generation " << iteration << "\n\n";

    if(avecIndices)
    {
        if(grille.getNbColonnes() > 10)
        {
            std::cout << "    ";

            for(int j = 0; j < grille.getNbColonnes(); j++)
            {
                std::cout << (j / 10) % 10 << ' ';
            }

            std::cout << '\n';
        }

        std::cout << "    ";

        for(int j = 0; j < grille.getNbColonnes(); j++)
        {
            std::cout << j % 10 << ' ';
        }

        std::cout << '\n';
    }

    for(int i = 0; i < grille.getNbLignes(); i++)
    {
        if(avecIndices)
        {
            std::cout << std::setw(3) << i << ' ';
        }

        for(int j = 0; j < grille.getNbColonnes(); j++)
        {
            std::cout << symbole(*grille.obtenirCellule(i, j)) << ' ';
        }

        std::cout << '\n';
    }

    if(avecIndices)
    {
        std::cout << "\nO vivante   . morte   # obstacle vivant   x obstacle mort\n";
    }

    std::cout << std::flush;
}

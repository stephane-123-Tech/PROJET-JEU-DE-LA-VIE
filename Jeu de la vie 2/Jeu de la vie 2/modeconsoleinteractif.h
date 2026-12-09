#ifndef MODECONSOLEINTERACTIF_H
#define MODECONSOLEINTERACTIF_H

#include <string>

#include "mode.h"
#include "vueconsole.h"
#include "actiongenerationsuivante.h"
#include "actionaleatoire.h"
#include "actionreset.h"

class Simulation;

// Jouer dans le terminal : la grille est affichee, puis l'utilisateur tape une commande.
//   Entree          : generation suivante
//   a               : grille aleatoire
//   r               : reset (grille vide)
//   ligne colonne   : change l'etat d'une cellule
//   q               : quitter
class ModeConsoleInteractif : public Mode
{
private:

    Simulation& simulation;

    VueConsole vue;

    ActionGenerationSuivante suivante;
    ActionAleatoire aleatoire;
    ActionReset reset;

    // Renvoie le message a afficher apres la commande
    std::string basculerCellule(int ligne, int colonne);

public:

    explicit ModeConsoleInteractif(Simulation& simulation);

    void executer() override;
};

#endif

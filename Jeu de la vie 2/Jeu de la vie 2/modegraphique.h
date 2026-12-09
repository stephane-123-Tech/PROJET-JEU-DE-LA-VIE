#ifndef MODEGRAPHIQUE_H
#define MODEGRAPHIQUE_H

#include "mode.h"
#include "vuesfml.h"
#include "actiondemarrer.h"
#include "actionpause.h"
#include "actionreset.h"
#include "actionaleatoire.h"
#include "actiongenerationsuivante.h"
#include "actionaccelerer.h"
#include "actionralentir.h"

class Simulation;

// Affiche la simulation dans une fenetre. Les touches declenchent des Actions :
// Espace = demarrer/pause, N = generation suivante, R = reset,
// A = aleatoire, Haut/Bas = vitesse. Clic gauche : naitre, clic droit : mourir.
class ModeGraphique : public Mode
{
private:

    Simulation& simulation;

    VueSFML vue;

    ActionDemarrer demarrer;
    ActionPause pause;
    ActionReset reset;
    ActionAleatoire aleatoire;
    ActionGenerationSuivante suivante;
    ActionAccelerer accelerer;
    ActionRalentir ralentir;

    void traiterEvenements();

    void mettreAJourTitre();

public:

    explicit ModeGraphique(Simulation& simulation);

    void executer() override;
};

#endif

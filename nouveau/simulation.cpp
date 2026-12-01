#include "simulation.h"
#include "grille.h"

Simulation::Simulation(
    Grille* grille,
    Regle* regle)
    : grille(grille),
      regle(regle),
      vitesse(1.f),
      enCours(false)
{
}

void Simulation::demarrer()
{
    enCours = true;
}

void Simulation::pause()
{
    enCours = false;
}

void Simulation::reprendre()
{
    enCours = true;
}

void Simulation::arreter()
{
    enCours = false;
}

void Simulation::mettreAJour()
{
    if(enCours)
    {
        grille->prochaineGeneration();
    }
}

void Simulation::reinitialiser()
{
    grille->initialiserAleatoire();
}

bool Simulation::estEnCours() const
{
    return enCours;
}

Grille*
Simulation::getGrille()
{
    return grille;
}
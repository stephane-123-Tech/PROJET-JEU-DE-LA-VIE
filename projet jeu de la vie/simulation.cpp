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
    enCours = false;
    grille->vider();
}

void Simulation::initialiserAleatoire()
{
    grille->initialiserAleatoire();
}

void Simulation::generationSuivante()
{
    grille->prochaineGeneration();
}

void Simulation::accelerer()
{
    if(vitesse < 8.f)
    {
        vitesse *= 2.f;
    }
}

void Simulation::ralentir()
{
    if(vitesse > 0.25f)
    {
        vitesse /= 2.f;
    }
}

float Simulation::getIntervalle() const
{
    return 0.2f / vitesse;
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
#include "simulation.h"
#include "grille.h"

Simulation::Simulation(
    Grille* grille)
    : grille(grille),
      vitesse(1.f),
      enCours(false),
      iteration(0),
      iterationMax(0),
      stable(false)
{
}

void Simulation::demarrer()
{
    if(!estTerminee())
    {
        enCours = true;
    }
}

void Simulation::pause()
{
    enCours = false;
}

void Simulation::mettreAJour()
{
    if(enCours)
    {
        generationSuivante();

        if(estTerminee())
        {
            enCours = false;
        }
    }
}

void Simulation::reinitialiser()
{
    enCours = false;
    iteration = 0;
    stable = false;
    grille->vider();
}

void Simulation::initialiserAleatoire()
{
    iteration = 0;
    stable = false;
    grille->initialiserAleatoire();
}

bool Simulation::generationSuivante()
{
    bool aChange = grille->prochaineGeneration();

    iteration++;

    if(!aChange)
    {
        stable = true;
    }

    return aChange;
}

void Simulation::modifierCellule(
    int ligne,
    int colonne,
    bool vivante)
{
    if(ligne < 0 || ligne >= grille->getNbLignes()
       || colonne < 0 || colonne >= grille->getNbColonnes())
    {
        return;
    }

    Cellule* cellule =
        grille->obtenirCellule(ligne, colonne);

    if(vivante)
    {
        cellule->naitre();
    }
    else
    {
        cellule->mourir();
    }

    // La grille a ete modifiee : elle peut a nouveau evoluer
    stable = false;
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

void Simulation::setIterationMax(int max)
{
    iterationMax = max;
}

float Simulation::getIntervalle() const
{
    return 0.2f / vitesse;
}

bool Simulation::estEnCours() const
{
    return enCours;
}

bool Simulation::estStable() const
{
    return stable;
}

bool Simulation::estTerminee() const
{
    return stable
        || (iterationMax > 0 && iteration >= iterationMax);
}

int Simulation::getIteration() const
{
    return iteration;
}

Grille*
Simulation::getGrille()
{
    return grille;
}

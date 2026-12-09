#include "etatmort.h"

const EtatMort& EtatMort::instance()
{
    static EtatMort etat;
    return etat;
}

bool EtatMort::estVivant() const
{
    return false;
}

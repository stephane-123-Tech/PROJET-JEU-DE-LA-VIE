#include "etatvivant.h"

const EtatVivant& EtatVivant::instance()
{
    static EtatVivant etat;
    return etat;
}

bool EtatVivant::estVivant() const
{
    return true;
}

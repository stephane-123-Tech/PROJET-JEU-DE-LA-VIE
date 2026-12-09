#ifndef ETATVIVANT_H
#define ETATVIVANT_H

#include "etat.h"

class EtatVivant : public Etat
{
public:

    // Un seul objet partagé par toutes les cellules
    static const EtatVivant& instance();

    bool estVivant() const override;

private:

    EtatVivant() = default;
};

#endif

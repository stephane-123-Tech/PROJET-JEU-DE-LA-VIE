#ifndef ETATMORT_H
#define ETATMORT_H

#include "etat.h"

class EtatMort : public Etat
{
public:

    static const EtatMort& instance();

    bool estVivant() const override;

private:

    EtatMort() = default;
};

#endif

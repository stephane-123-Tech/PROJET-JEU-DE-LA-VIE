#ifndef CALCULATRICE_H
#define CALCULATRICE_H

#include <string>

#include "pilevaleurs.h"
#include "pileoperateurs.h"

class Calculatrice
{
private:

    PileValeurs operandes;

    PileOperateurs operateurs;

public:

    int evaluer(
        const std::string& expression);

private:

    int calculer(
        int a,
        int b,
        char op);
};

#endif
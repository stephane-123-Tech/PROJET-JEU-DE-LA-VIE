#ifndef REGLECONWAY_H
#define REGLECONWAY_H

#include "regle.h"

class RegleConway : public Regle
{
public:

    bool calculerEtat(
        CelluleJeu* cellule)
        override;
};

#endif
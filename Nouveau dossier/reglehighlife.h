#ifndef REGLEHIGHLIFE_H
#define REGLEHIGHLIFE_H

#include "regle.h"
#include "cellulejeu.h"

class RegleHighLife : public Regle
{
public:

    bool calculerEtat(CelluleJeu* cellule) override
    {
        int n = cellule->compterVoisinsVivants();

        if(cellule->estVivante())
        {
            return n == 2 || n == 3;
        }

        return n == 3 || n == 6;
    }
};

#endif

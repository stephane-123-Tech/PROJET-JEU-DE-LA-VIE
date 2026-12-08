#ifndef ACTIONALEATOIRE_H
#define ACTIONALEATOIRE_H

#include "action.h"

class ActionAleatoire
    : public Action
{
public:

    void executer(
        Simulation* simulation
    ) override;
};

#endif
#ifndef ACTIONRALENTIR_H
#define ACTIONRALENTIR_H

#include "action.h"
#include "simulation.h"

class ActionRalentir : public Action
{
public:

    void executer(Simulation* simulation) override
    {
        simulation->ralentir();
    }
};

#endif

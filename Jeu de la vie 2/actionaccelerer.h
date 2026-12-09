#ifndef ACTIONACCELERER_H
#define ACTIONACCELERER_H

#include "action.h"
#include "simulation.h"

class ActionAccelerer : public Action
{
public:

    void executer(Simulation* simulation) override
    {
        simulation->accelerer();
    }
};

#endif

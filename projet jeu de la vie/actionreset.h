#ifndef ACTIONRESET_H
#define ACTIONRESET_H

#include "action.h"

class ActionReset : public Action
{
public:

    void executer(
        Simulation* simulation
    ) override;
};

#endif
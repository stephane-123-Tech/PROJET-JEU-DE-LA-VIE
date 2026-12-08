#ifndef ACTIONPAUSE_H
#define ACTIONPAUSE_H

#include "action.h"

class ActionPause : public Action
{
public:

    void executer(
        Simulation* simulation
    ) override;
};

#endif
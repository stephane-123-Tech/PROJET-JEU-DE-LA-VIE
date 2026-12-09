#ifndef ACTIONDEMARRER_H
#define ACTIONDEMARRER_H

#include "action.h"

class ActionDemarrer : public Action
{
public:

    void executer(
        Simulation* simulation
    ) override;
};

#endif
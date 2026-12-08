#ifndef ACTIONGENERATIONSUIVANTE_H
#define ACTIONGENERATIONSUIVANTE_H

#include "action.h"

class ActionGenerationSuivante
    : public Action
{
public:

    void executer(
        Simulation* simulation
    ) override;
};

#endif
#ifndef ACTION_H
#define ACTION_H

class Simulation;

class Action
{
public:

    virtual ~Action() = default;

    virtual void executer(
        Simulation* simulation
    ) = 0;
};

#endif
#include "actionpause.h"
#include "simulation.h"

void ActionPause::executer(
    Simulation* simulation)
{
    simulation->pause();
}
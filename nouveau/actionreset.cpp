#include "actionreset.h"
#include "simulation.h"

void ActionReset::executer(
    Simulation* simulation)
{
    simulation->reinitialiser();
}
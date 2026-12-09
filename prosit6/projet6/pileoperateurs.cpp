#include "pileoperateurs.h"

void PileOperateurs::push(
    char operateur)
{
    pile.push(operateur);
}

char PileOperateurs::pop()
{
    char op = pile.top();

    pile.pop();

    return op;
}

char PileOperateurs::top() const
{
    return pile.top();
}

bool PileOperateurs::vide() const
{
    return pile.empty();
}

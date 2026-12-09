#include "pilevaleurs.h"

void PileValeurs::push(int valeur)
{
    pile.push(valeur);
}

int PileValeurs::pop()
{
    int valeur = pile.top();

    pile.pop();

    return valeur;
}

int PileValeurs::top() const
{
    return pile.top();
}

bool PileValeurs::vide() const
{
    return pile.empty();
}
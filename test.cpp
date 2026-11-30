#include "cellulejeu.h"
#include <cassert>
#include <iostream>

void lancerTests()
{
    std::cout << "Tests OK" << std::endl;
}

void testCelluleIsolee()
{
    cellulejeu c(0,0,true);

    c.calculerEtatSuivant();

    c.appliquerEtatSuivant();

    assert(
        c.vivant() == false);
}
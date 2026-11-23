#pragma once
#include <iostream>
#include <cmath>
#include "polygone.cpp"
#include "point.cpp"
#include "figure.cpp"
using namespace std;

class Carre : public Polygone
{
protected:
    double cote;

public:
    Carre(double cote)
        : Polygone({}),
          cote(cote) {}

    double calculerAire() const override
    {
        return cote * cote;
    }

    double calculerPerimetre() const override
    {
        return 4 * cote;
    }

    void afficher() const override
    {
        cout << "Carre" << endl;
    }
};
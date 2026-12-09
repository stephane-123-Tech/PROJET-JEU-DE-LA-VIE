#pragma once
#include <iostream>
#include <cmath>
#include "polygone.cpp"
#include "point.cpp"
#include "figure.cpp"
using namespace std;

class Rectangle : public Polygone
{
protected:
    double longueur;
    double largeur;

public:
    Rectangle(double longueur, double largeur)
        : Polygone({}),
          longueur(longueur),
          largeur(largeur) {}

    double calculerAire() const override
    {
        return longueur * largeur;
    }

    double calculerPerimetre() const override
    {
        return 2 * (longueur + largeur);
    }

    void afficher() const override
    {
        cout << "Rectangle" << endl;
    }
};
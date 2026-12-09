#pragma once
#include <iostream>
#include <string>
using namespace std;

class FigureGeometrique {
protected:
    string nom;

public:
    FigureGeometrique(const string& nom) : nom(nom) {}

    virtual double calculerAire() const = 0;
    virtual double calculerPerimetre() const = 0;
    virtual void afficher() const = 0;

    virtual ~FigureGeometrique() {}

    string getNom() const { return nom; }
};
#pragma once
#include <iostream>
#include <cmath>
#include <string>
#include "figure.cpp"
#include "point.cpp"
using namespace std;

const double PI = 3.141592653589793;

class Cercle : public FigureGeometrique {
private:
    Point centre;
    double rayon;

public:
    Cercle(Point centre, double rayon) : FigureGeometrique("Cercle"), centre(centre), rayon(rayon) {}

    double calculerAire() const override {
        return PI * rayon * rayon;
    }

    double calculerPerimetre() const override {
        return 2 * PI * rayon;
    }

    void afficher() const override {
        cout << "Cercle de centre (" << centre.getX() << ", " << centre.getY() << ") et de rayon " << rayon << endl;
    }
};
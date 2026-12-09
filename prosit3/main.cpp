#include <iostream>
#include <vector>
#include <cmath>
#include "point.cpp"
#include "figure.cpp"
#include "polygone.cpp"
#include "cercle.cpp"
#include "carre.cpp"
#include "rectangle.cpp"
#include "triangle.cpp"

using namespace std;

int main()
{
    vector<FigureGeometrique*> figures;

    figures.push_back(new Cercle(Point(0, 0), 5));
    figures.push_back(new Carre(4));
    figures.push_back(new Rectangle(6, 3));
    figures.push_back(
        new Triangle(
            Point(0, 0),
            Point(4, 0),
            Point(2, 3)));

    for (FigureGeometrique* figure : figures)
    {
        figure->afficher();

        cout << "Aire : "
             << figure->calculerAire()
             << endl;

        cout << "Perimetre : "
             << figure->calculerPerimetre()
             << endl;

        cout << "-------------------"
             << endl;
    }

    for (FigureGeometrique* figure : figures)
    {
        delete figure;
    }

    return 0;
}
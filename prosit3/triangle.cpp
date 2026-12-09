#pragma once
#include <iostream>
#include <cmath>
#include "polygone.cpp"
#include "point.cpp"
#include "figure.cpp"
using namespace std;

class Triangle : public Polygone
{
public:
    Triangle(Point p1, Point p2, Point p3)
        : Polygone({p1, p2, p3}) {}

    double distance(const Point& p1, const Point& p2) const
    {
        return sqrt(pow(p2.getX() - p1.getX(), 2) +
                    pow(p2.getY() - p1.getY(), 2));
    }

    double calculerPerimetre() const override
    {
        double a = distance(sommets[0], sommets[1]);
        double b = distance(sommets[1], sommets[2]);
        double c = distance(sommets[2], sommets[0]);
        return a + b + c;
    }
    double calculerAire() const override
    {
        double a = distance(sommets[0], sommets[1]);
        double b = distance(sommets[1], sommets[2]);
        double c = distance(sommets[2], sommets[0]);

        double s = (a + b + c) / 2;

        return sqrt(s * (s - a) * (s - b) * (s - c));
    }

    void afficher() const override
    {
        cout << "Triangle" << endl;
    }
};
#pragma once
#include <iostream>
using namespace std;

class Point
{
protected:
    double x;
    double y;

public:
    Point(double x = 0, double y = 0)
        : x(x), y(y) {}

    double getX() const { return x; }
    double getY() const { return y; }

    void afficher() const
    {
        cout << "(" << x << ", " << y << ")";
    }
};
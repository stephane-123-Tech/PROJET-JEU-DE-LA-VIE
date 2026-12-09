#pragma once
#include <iostream>
#include <vector>
#include"figure.cpp"
#include "point.cpp"
using namespace std;

class Polygone : public FigureGeometrique
{
protected:
    vector<Point> sommets;

public:
    Polygone(const vector<Point>& sommets)
        : FigureGeometrique("Polygone"), sommets(sommets) {}

    int getNombreSommets() const
    {
        return sommets.size();
    }
};
#include "monome.h"
#include <cmath>

using namespace std;

namespace Algebra
{
    monome::monome(
        double coefficient,
        int exponent)
        :
        coefficient(coefficient),
        exponent(exponent)
    {
    }

    double monome::evaluate(
        double x) const
    {
        return coefficient * pow(x, exponent);
    }

    void monome::display() const
    {
        cout
        << coefficient
        << "x^"
        << exponent;
    }
}
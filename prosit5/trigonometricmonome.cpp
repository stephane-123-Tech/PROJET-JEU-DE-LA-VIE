#include "trigonometricmonome.h"
#include <cmath>

using namespace std;

namespace Algebra
{
    trigonometricmonome::
    trigonometricmonome(
        double coefficient,
        int exponent)
        :
        monome(
            coefficient,
            exponent)
    {
    }

    double trigonometricmonome::
    evaluate(
        double x) const
    {
        return coefficient *
               sin(
               pow(x, exponent));
    }

    void trigonometricmonome::
    display() const
    {
        cout
        << coefficient
        << "sin(x^"
        << exponent
        << ")";
    }
}
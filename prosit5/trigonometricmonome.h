#ifndef TRIGONOMETRICMONOME_H
#define TRIGONOMETRICMONOME_H

#include "monome.h"

namespace Algebra
{
    class trigonometricmonome
        : public monome
    {
    public:

        trigonometricmonome(
            double coefficient,
            int exponent);

        double evaluate(
            double x) const override;

        void display() const override;
    };
}

#endif
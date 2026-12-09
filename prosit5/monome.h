#ifndef MONOME_H
#define MONOME_H

#include <iostream>

namespace Algebra
{
    class monome
    {
    protected:

        double coefficient;
        int exponent;

    public:

        monome(
            double coefficient,
            int exponent);

        virtual ~monome() = default;

        virtual double evaluate(
            double x) const;

        virtual void display() const;
    };
}

#endif
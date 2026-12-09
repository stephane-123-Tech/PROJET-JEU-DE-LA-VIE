#ifndef POLYNOME_H
#define POLYNOME_H

#include <vector>
#include <memory>

#include "monome.h"

namespace Algebra
{
    class polynome
    {
    private:

        std::vector<
            std::shared_ptr<monome>
        > terms;

    public:

        void addTerm(
            std::shared_ptr<monome> term);

        double evaluate(
            double x) const;

        void display() const;
    };
}

#endif
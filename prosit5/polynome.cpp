#include "polynome.h"

using namespace std;

namespace Algebra
{
    void polynome::addTerm(
        shared_ptr<monome> term)
    {
        terms.push_back(term);
    }

    double polynome::evaluate(
        double x) const
    {
        double result = 0;

        for(auto term : terms)
        {
            result += term->evaluate(x);
        }

        return result;
    }

    void polynome::display() const
    {
        for(size_t i = 0;
            i < terms.size();
            i++)
        {
            terms[i]->display();

            if(i != terms.size()-1)
            {
                cout << " + ";
            }
        }

        cout << endl;
    }
}
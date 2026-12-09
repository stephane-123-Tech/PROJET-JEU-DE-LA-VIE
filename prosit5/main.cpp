#include <iostream>
#include <memory>

#include "polynome.h"
#include "trigonometricmonome.h"

using namespace std;
using namespace Algebra;

int main()
{
    polynome p;

    p.addTerm(
        make_shared<monome>(
            3,
            2));

    p.addTerm(
        make_shared<monome>(
            2,
            1));

    p.addTerm(
        make_shared<monome>(
            1,
            0));

    cout
        << "polynome : ";

    p.display();

    cout
        << "Evaluation pour x=2 : "
        << p.evaluate(2)
        << endl;

    cout << endl;

    polynome trigo;

    trigo.addTerm(
        make_shared<
        trigonometricmonome>(
        4,
        2));

    cout
        << "polynome specialise : ";

    trigo.display();

    cout
        << "Evaluation pour x=2 : "
        << trigo.evaluate(2)
        << endl;

    return 0;
}
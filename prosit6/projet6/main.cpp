#include <iostream>

#include "calculatrice.h"

using namespace std;

int main()
{
    Calculatrice calculatrice;

    string expression =
        "(((2+3)-10)*2)";

    int resultat =
        calculatrice.evaluer(
            expression);

    cout
        << expression
        << " = "
        << resultat
        << endl;

    return 0;
}
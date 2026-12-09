#include "calculatrice.h"

#include <cctype>

int Calculatrice::calculer(
    int a,
    int b,
    char op)
{
    switch(op)
    {
        case '+':
            return a+b;

        case '-':
            return a-b;

        case '*':
            return a*b;

        case '/':
            return a/b;
    }

    return 0;
}

int Calculatrice::evaluer(
    const std::string& expression)
{
    for(char c : expression)
    {
        if(c == '(')
        {
            continue;
        }

        if(std::isdigit(c))
        {
            operandes.push(
                c-'0');
        }

        else if(
            c=='+' ||
            c=='-' ||
            c=='*' ||
            c=='/')
        {
            operateurs.push(c);
        }

        else if(c == ')')
        {
            int b =
                operandes.pop();

            int a =
                operandes.pop();

            char op =
                operateurs.pop();

            int resultat =
                calculer(
                a,b,op);

            operandes.push(
                resultat);
        }
    }

    return operandes.pop();
}
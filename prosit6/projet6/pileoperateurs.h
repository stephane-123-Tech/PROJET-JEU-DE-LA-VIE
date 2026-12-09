#ifndef PILEOPERATEURS_H
#define PILEOPERATEURS_H

#include <stack>

class PileOperateurs
{
private:

    std::stack<char> pile;

public:

    void push(char operateur);

    char pop();

    char top() const;

    bool vide() const;
};

#endif
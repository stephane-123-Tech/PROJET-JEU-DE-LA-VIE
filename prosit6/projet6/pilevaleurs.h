#ifndef PILEVALEURS_H
#define PILEVALEURS_H

#include <stack>

class PileValeurs
{
private:

    std::stack<int> pile;

public:

    void push(int valeur);

    int pop();

    int top() const;

    bool vide() const;
};

#endif
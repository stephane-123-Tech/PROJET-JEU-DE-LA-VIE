#ifndef REGLE_H
#define REGLE_H

class CelluleJeu;

class Regle
{
public:

    virtual ~Regle() = default;

    virtual bool calculerEtat(
        CelluleJeu* cellule) = 0;
};

#endif
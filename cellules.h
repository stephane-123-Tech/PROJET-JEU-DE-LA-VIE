#ifndef CELLULE_H
#define CELLULE_H

class cellule
{
protected:

    bool etat;
    int x;
    int y;

public:

    cellule(
        int x,
        int y,
        bool etat = false);

    bool vivant() const;

    void naitre();

    void mourir();
};

#endif
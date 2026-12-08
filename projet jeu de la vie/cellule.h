#ifndef CELLULE_H
#define CELLULE_H

class Cellule
{
protected:
    int x;
    int y;

    bool etat;
    bool etatSuivant;

public:
    Cellule(int x, int y);

    virtual ~Cellule() = default;

    bool estVivante() const;

    void naitre();

    void mourir();

    virtual void calculerEtatSuivant() = 0;

    virtual void appliquerEtatSuivant() = 0;
};

#endif
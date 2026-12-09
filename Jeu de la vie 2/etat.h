#ifndef ETAT_H
#define ETAT_H

// Etat d'une cellule : vivant ou mort (patron Etat)
class Etat
{
public:

    virtual ~Etat() = default;

    virtual bool estVivant() const = 0;
};

#endif

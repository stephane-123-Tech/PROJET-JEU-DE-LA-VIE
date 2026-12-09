#ifndef MODE_H
#define MODE_H

// Mode d'execution du programme (console ou graphique)
class Mode
{
public:

    virtual ~Mode() = default;

    virtual void executer() = 0;
};

#endif

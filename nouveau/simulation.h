#ifndef SIMULATION_H
#define SIMULATION_H

class Grille;
class Regle;

class Simulation
{
private:

    Grille* grille;

    Regle* regle;

    float vitesse;

    bool enCours;

public:

    Simulation(
        Grille* grille,
        Regle* regle
    );

    void demarrer();

    void pause();

    void reprendre();

    void arreter();

    void mettreAJour();

    void reinitialiser();

    bool estEnCours() const;

    Grille* getGrille();
};

#endif
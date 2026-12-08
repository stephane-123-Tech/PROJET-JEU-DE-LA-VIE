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

    void initialiserAleatoire();

    void generationSuivante();

    void accelerer();

    void ralentir();

    float getIntervalle() const;

    bool estEnCours() const;

    Grille* getGrille();
};

#endif
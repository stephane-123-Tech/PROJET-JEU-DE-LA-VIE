#ifndef SIMULATION_H
#define SIMULATION_H

class Grille;

class Simulation
{
private:

    Grille* grille;

    float vitesse;

    bool enCours;

    int iteration;

    // 0 = pas de limite
    int iterationMax;

    // Vrai quand une generation n'a rien change
    bool stable;

public:

    explicit Simulation(
        Grille* grille
    );

    void demarrer();

    void pause();

    void mettreAJour();

    void reinitialiser();

    void initialiserAleatoire();

    // Renvoie vrai si la grille a evolue
    bool generationSuivante();

    // Change l'etat d'une cellule (clic de l'utilisateur)
    void modifierCellule(
        int ligne,
        int colonne,
        bool vivante
    );

    void accelerer();

    void ralentir();

    void setIterationMax(int max);

    float getIntervalle() const;

    bool estEnCours() const;

    bool estStable() const;

    // Stable ou nombre d'iterations maximal atteint
    bool estTerminee() const;

    int getIteration() const;

    Grille* getGrille();
};

#endif

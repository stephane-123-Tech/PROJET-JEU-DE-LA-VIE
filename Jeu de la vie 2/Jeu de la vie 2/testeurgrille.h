#ifndef TESTEURGRILLE_H
#define TESTEURGRILLE_H

class Grille;

class TesteurGrille
{
public:

    // Fait evoluer "initiale" de nbIterations generations et la compare a "attendue"
    static bool verifier(
        Grille& initiale,
        const Grille& attendue,
        int nbIterations
    );

    // Lance tous les tests et renvoie le nombre de tests en echec
    static int lancerTousLesTests();
};

#endif

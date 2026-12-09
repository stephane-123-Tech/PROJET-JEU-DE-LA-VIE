#ifndef VUECONSOLE_H
#define VUECONSOLE_H

class Grille;
class Cellule;

// Affiche la grille dans le terminal (equivalent texte de VueSFML).
// O = vivante, . = morte, # = obstacle vivant, x = obstacle mort
class VueConsole
{
private:

    // Affiche les numeros de lignes et de colonnes (utile pour jouer)
    bool avecIndices;

    // Vrai si la sortie est un vrai terminal (on peut alors effacer l'ecran)
    bool terminal;

    static char symbole(const Cellule& cellule);

public:

    explicit VueConsole(bool avecIndices = false);

    void afficher(
        const Grille& grille,
        int iteration
    ) const;
};

#endif

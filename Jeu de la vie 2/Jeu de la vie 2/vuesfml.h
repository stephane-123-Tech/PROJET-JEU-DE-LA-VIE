#ifndef VUESFML_H
#define VUESFML_H

#include <SFML/Graphics.hpp>

#include <optional>
#include <string>

class Grille;

// Seule classe (avec ModeGraphique) qui connait SFML.
// Elle lit la grille pour la dessiner mais ne la modifie jamais.
class VueSFML
{
private:

    float tailleCellule;

    sf::RenderWindow fenetre;

    sf::RectangleShape forme;

    std::string titre;

    static float calculerTaille(const Grille& grille);

public:

    explicit VueSFML(const Grille& grille);

    bool estOuverte() const;

    void fermer();

    std::optional<sf::Event> evenementSuivant();

    // Convertit une position en pixels en (ligne, colonne)
    bool convertirClic(
        const sf::Vector2i& position,
        int& ligne,
        int& colonne
    ) const;

    void setTitre(const std::string& nouveauTitre);

    void afficher(const Grille& grille);
};

#endif

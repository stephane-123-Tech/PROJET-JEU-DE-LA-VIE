#include "vuesfml.h"
#include "grille.h"
#include "cellule.h"

#include <algorithm>

float VueSFML::calculerTaille(const Grille& grille)
{
    int plusGrand = std::max(
        grille.getNbLignes(),
        grille.getNbColonnes());

    // Cellules de 20 px au maximum, fenetre d'environ 900 px au maximum
    float taille = 900.f / static_cast<float>(plusGrand);

    return std::clamp(taille, 4.f, 20.f);
}

VueSFML::VueSFML(const Grille& grille)
    : tailleCellule(calculerTaille(grille)),
      fenetre(
          sf::VideoMode({
              static_cast<unsigned int>(
                  grille.getNbColonnes() * tailleCellule),
              static_cast<unsigned int>(
                  grille.getNbLignes() * tailleCellule)
          }),
          "Jeu de la Vie"),
      forme(sf::Vector2f(tailleCellule, tailleCellule))
{
    fenetre.setFramerateLimit(60);

    forme.setOutlineThickness(1.f);
    forme.setOutlineColor(sf::Color(220, 220, 220));
}

bool VueSFML::estOuverte() const
{
    return fenetre.isOpen();
}

void VueSFML::fermer()
{
    fenetre.close();
}

std::optional<sf::Event> VueSFML::evenementSuivant()
{
    return fenetre.pollEvent();
}

bool VueSFML::convertirClic(
    const sf::Vector2i& position,
    int& ligne,
    int& colonne) const
{
    if(position.x < 0 || position.y < 0)
    {
        return false;
    }

    colonne = static_cast<int>(position.x / tailleCellule);
    ligne = static_cast<int>(position.y / tailleCellule);

    return true;
}

void VueSFML::setTitre(const std::string& nouveauTitre)
{
    // On ne change le titre que s'il est different
    if(nouveauTitre != titre)
    {
        titre = nouveauTitre;
        fenetre.setTitle(titre);
    }
}

void VueSFML::afficher(const Grille& grille)
{
    fenetre.clear(sf::Color::White);

    for(int i = 0; i < grille.getNbLignes(); i++)
    {
        for(int j = 0; j < grille.getNbColonnes(); j++)
        {
            const Cellule* cellule =
                grille.obtenirCellule(i, j);

            forme.setPosition(
                sf::Vector2f(
                    j * tailleCellule,
                    i * tailleCellule));

            if(cellule->estObstacle())
            {
                // Rouge fonce : obstacle vivant, rouge clair : obstacle mort
                if(cellule->estVivante())
                {
                    forme.setFillColor(sf::Color(200, 0, 0));
                }
                else
                {
                    forme.setFillColor(sf::Color(255, 180, 180));
                }
            }
            else if(cellule->estVivante())
            {
                forme.setFillColor(sf::Color::Black);
            }
            else
            {
                forme.setFillColor(sf::Color::White);
            }

            fenetre.draw(forme);
        }
    }

    fenetre.display();
}

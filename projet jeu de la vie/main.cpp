#include <SFML/Graphics.hpp>

#include "regleconway.h"
#include "grille.h"
#include "simulation.h"
#include "cellule.h"
#include "actiondemarrer.h"
#include "cellulejeu.h"
#include "actionpause.h"
#include "celluleobstacle.h"
#include "actionreset.h"
#include "actionaleatoire.h"
#include "actiongenerationsuivante.h"
#include "actionaccelerer.h"
#include "actionralentir.h"

#include <cstdlib>
#include <ctime>

int main()
{
    std::srand(std::time(nullptr));

    const int lignes = 40;
    const int colonnes = 40;

    const float tailleCellule = 20.f;

    sf::RenderWindow window(
        sf::VideoMode({800, 800}),
        "Jeu de la Vie"
    );

    RegleConway regle;

    Grille grille(
        lignes,
        colonnes,
        &regle
    );

    grille.initialiserAleatoire();

    Simulation simulation(
        &grille,
        &regle
    );

    ActionDemarrer demarrer;
    demarrer.executer(&simulation);

    ActionPause pause;
    ActionReset reset;
    ActionAleatoire aleatoire;
    ActionGenerationSuivante suivante;
    ActionAccelerer accelerer;
    ActionRalentir ralentir;

    sf::Clock horloge;

    while(window.isOpen())
    {
        while(auto event = window.pollEvent())
        {
            if(event->is<sf::Event::Closed>())
            {
                window.close();
            }

            if(event->is<sf::Event::MouseButtonPressed>())
             {
                auto position =
                    sf::Mouse::getPosition(window);

                int colonne =
                    position.x /
                    tailleCellule;

                int ligne =
                    position.y /
                    tailleCellule;

                if(
                    ligne >= 0
                    &&
                    ligne <
                    grille.getNbLignes()
                    &&
                    colonne >= 0
                    &&
                    colonne <
                    grille.getNbColonnes()
                )
                {
                    grille.obtenirCellule(
                            ligne,
                            colonne
                        )
                        ->naitre();
                }
            }

            if(auto touche = event->getIf<sf::Event::KeyPressed>())
            {
                switch(touche->code)
                {
                    case sf::Keyboard::Key::Space:
                        if(simulation.estEnCours())
                            pause.executer(&simulation);
                        else
                            demarrer.executer(&simulation);
                        break;
                    case sf::Keyboard::Key::N:
                        suivante.executer(&simulation);
                        break;
                    case sf::Keyboard::Key::R:
                        reset.executer(&simulation);
                        break;
                    case sf::Keyboard::Key::A:
                        aleatoire.executer(&simulation);
                        break;
                    case sf::Keyboard::Key::Up:
                        accelerer.executer(&simulation);
                        break;
                    case sf::Keyboard::Key::Down:
                        ralentir.executer(&simulation);
                        break;
                    default:
                        break;
                }
            }
        }

        if(
            horloge
                .getElapsedTime()
                .asSeconds()
            >= simulation.getIntervalle()
        )
        {
            simulation.mettreAJour();

            horloge.restart();
        }

        window.clear(
            sf::Color::White
        );

        for(
            int i = 0;
            i < grille.getNbLignes();
            i++
        )
        {
            for(
                int j = 0;
                j < grille.getNbColonnes();
                j++
            )
            {
                sf::RectangleShape cellule(
                    sf::Vector2f(
                        tailleCellule,
                        tailleCellule
                    )
                );

                cellule.setPosition(
                    sf::Vector2f(
                        j * tailleCellule,
                        i * tailleCellule
                    )
                );

                CelluleObstacle* obstacle =
    dynamic_cast<CelluleObstacle*>(
        grille.obtenirCellule(i,j)
    );
                
                if(obstacle !=nullptr)
                {
                    cellule.setFillColor(
                        sf::Color::Red
                    );
                }
                else if(
                    grille
                        .obtenirCellule(
                            i,
                            j
                        )
                        ->estVivante()
                )
                {
                    cellule.setFillColor(
                        sf::Color::Black
                    );
                }
                else
                {
                    cellule.setFillColor(
                        sf::Color::White
                    );
                }

                cellule.setOutlineThickness(
                    1.f
                );

                cellule.setOutlineColor(
                    sf::Color(220,220,220)
                );

                window.draw(cellule);
            }
        }

        window.display();
    }

    return 0;
}
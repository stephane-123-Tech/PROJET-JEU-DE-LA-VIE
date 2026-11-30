#include <SFML/Graphics.hpp>
#include "grille.h"
#include <cstdlib>
#include <ctime>
#include <iostream>

int main()
{
    sf::RenderWindow window(
        sf::VideoMode({800, 800}),
        "Jeu de la Vie"
    );

    grille g(40, 40);

    for(int i = 0; i < g.getNbLignes(); i++)
{
    for(int j = 0; j < g.getNbColonnes(); j++)
    {
        if(rand() % 3 == 0)
        {
            g.getCellules()[i][j].naitre();
        }
    }
}

    srand(time(nullptr));

    for(int i = 0; i < g.getNbLignes(); i++)
    {
    for(int j = 0; j < g.getNbColonnes(); j++)
    {
        if(rand() % 4 == 0)
        {
            g.getCellules()[i][j].naitre();
        }
    }
    }

    const float tailleCellule = 20.f;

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
            auto position = sf::Mouse::getPosition(window);

            int col = position.x / tailleCellule;
            int lig = position.y / tailleCellule;

            if(lig >= 0 &&
               lig < g.getNbLignes() &&
               col >= 0 &&
               col < g.getNbColonnes())
            {
                g.getCellules()[lig][col].naitre();
            }
        }
    }

    if(horloge.getElapsedTime().asSeconds() >= 0.1f)
    {
        g.ProchaineGeneration();
        horloge.restart();
    }

    window.clear(sf::Color::White);

    for(int i = 0; i < g.getNbLignes(); i++)
    {
        for(int j = 0; j < g.getNbColonnes(); j++)
        {
            sf::RectangleShape cellule(
                sf::Vector2f(tailleCellule, tailleCellule)
            );

            cellule.setPosition(
                sf::Vector2f(
                    j * tailleCellule,
                    i * tailleCellule
                )
            );

            if(g.getCellules()[i][j].vivant())
            {
                cellule.setFillColor(sf::Color::Black);
            }
            else
            {
                cellule.setFillColor(sf::Color::White);
            }

            cellule.setOutlineThickness(1.f);
            cellule.setOutlineColor(sf::Color(180,180,180));

            window.draw(cellule);
        }
    }

    window.display();
}

    return 0;
}

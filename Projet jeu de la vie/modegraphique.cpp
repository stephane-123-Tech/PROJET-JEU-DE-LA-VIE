#include "modegraphique.h"
#include "simulation.h"
#include "grille.h"

#include <string>

ModeGraphique::ModeGraphique(Simulation& simulation)
    : simulation(simulation),
      vue(*simulation.getGrille())
{
}

void ModeGraphique::traiterEvenements()
{
    while(auto event = vue.evenementSuivant())
    {
        if(event->is<sf::Event::Closed>())
        {
            vue.fermer();
        }
        else if(auto clic = event->getIf<sf::Event::MouseButtonPressed>())
        {
            int ligne = 0;
            int colonne = 0;

            if(vue.convertirClic(clic->position, ligne, colonne))
            {
                if(clic->button == sf::Mouse::Button::Left)
                {
                    simulation.modifierCellule(ligne, colonne, true);
                }
                else if(clic->button == sf::Mouse::Button::Right)
                {
                    simulation.modifierCellule(ligne, colonne, false);
                }
            }
        }
        else if(auto touche = event->getIf<sf::Event::KeyPressed>())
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
}

void ModeGraphique::mettreAJourTitre()
{
    std::string etat;

    if(simulation.estTerminee())
        etat = "terminee";
    else if(simulation.estEnCours())
        etat = "en cours";
    else
        etat = "pause";

    vue.setTitre(
        "Jeu de la Vie - iteration "
        + std::to_string(simulation.getIteration())
        + " - " + etat);
}

void ModeGraphique::executer()
{
    // La simulation demarre au lancement du programme
    demarrer.executer(&simulation);

    sf::Clock horloge;

    while(vue.estOuverte())
    {
        traiterEvenements();

        if(horloge.getElapsedTime().asSeconds()
           >= simulation.getIntervalle())
        {
            simulation.mettreAJour();

            horloge.restart();
        }

        mettreAJourTitre();

        vue.afficher(*simulation.getGrille());
    }
}

#include <iostream>
#include <string>
#include <memory>
#include <limits>
#include "simulation.h"
#include "grille.h"
#include "regleconway.h"
#include "modeconsole.h"
#include "modeconsoleinteractif.h"
#include "modegraphique.h"

void afficherAide(const std::string& nomProg) {
    std::cout << "Usage: " << nomProg << " [options]\n\n"
              << "Options:\n"
              << "  -l <lignes>     Nombre de lignes de la grille (defaut: 20)\n"
              << "  -c <colonnes>   Nombre de colonnes de la grille (defaut: 40)\n"
              << "  -m <mode>       Mode: graphique (defaut), console, interactif\n"
              << "  -n <nb>         Nombre d'iterations en mode console (defaut: 50)\n"
              << "  -d <delai>      Delai entre iterations en ms (defaut: 200)\n"
              << "  -s              Mode silencieux (console uniquement)\n"
              << "  -t              Grille torique\n"
              << "  -o <unSur>      Ajouter des obstacles aleatoires (ex: 15 = 1 cellule sur 15)\n"
              << "  --help          Afficher cette aide\n";
}

void afficherMenuDemarrage(std::string& modeChoisi, int& lignes, int& colonnes, bool& torique, int& frequenceObstacles) {
    int choix = 0;

    std::cout << "=========================================\n";
    std::cout << "       JEU DE LA VIE - MENU PRINCIPAL    \n";
    std::cout << "=========================================\n";
    std::cout << "1. Mode Graphique (SFML)\n";
    std::cout << "2. Mode Console (Automatique)\n";
    std::cout << "3. Mode Console Interactif\n";
    std::cout << "4. Quitter\n";
    std::cout << "-----------------------------------------\n";

    while (true) {
        std::cout << "Votre choix (1-4) : ";
        if (std::cin >> choix && choix >= 1 && choix <= 4) {
            break;
        }
        std::cout << "Entree invalide. Veuillez saisir un chiffre entre 1 et 4.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    if (choix == 4) {
        std::cout << "Au revoir !\n";
        std::exit(0);
    }

    if (choix == 1) modeChoisi = "graphique";
    else if (choix == 2) modeChoisi = "console";
    else if (choix == 3) modeChoisi = "interactif";

    std::cout << "\n--- Configuration de la grille generee ---\n";
    std::cout << "Nombre de lignes (defaut 20) : ";
    if (!(std::cin >> lignes) || lignes <= 0) {
        lignes = 20;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    std::cout << "Nombre de colonnes (defaut 40) : ";
    if (!(std::cin >> colonnes) || colonnes <= 0) {
        colonnes = 40;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    char choixTorique;
    std::cout << "Grille torique ? (o/n) : ";
    std::cin >> choixTorique;
    torique = (choixTorique == 'o' || choixTorique == 'O');

    char choixObstacles;
    std::cout << "Ajouter des cellules obstacles ? (o/n) : ";
    std::cin >> choixObstacles;
    if (choixObstacles == 'o' || choixObstacles == 'O') {
        std::cout << "Frequence des obstacles (1 cellule sur N, defaut 15) : ";
        if (!(std::cin >> frequenceObstacles) || frequenceObstacles <= 0) {
            frequenceObstacles = 15;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    } else {
        frequenceObstacles = 0;
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "\n";
}

int main(int argc, char* argv[]) {
    int lignes = 20;
    int colonnes = 40;
    std::string modeChoisi = "graphique";
    int nbIterations = 50;
    int delaiMs = 200;
    bool silencieux = false;
    bool torique = false;
    int frequenceObstacles = 0;
    std::string prefixeSortie = "simulation";

    if (argc == 1) {
        afficherMenuDemarrage(modeChoisi, lignes, colonnes, torique, frequenceObstacles);
    } else {
        for (int i = 1; i < argc; ++i) {
            std::string arg = argv[i];

            if (arg == "--help") {
                afficherAide(argv[0]);
                return 0;
            } else if (arg == "-l" && i + 1 < argc) {
                lignes = std::stoi(argv[++i]);
            } else if (arg == "-c" && i + 1 < argc) {
                colonnes = std::stoi(argv[++i]);
            } else if (arg == "-m" && i + 1 < argc) {
                modeChoisi = argv[++i];
            } else if (arg == "-n" && i + 1 < argc) {
                nbIterations = std::stoi(argv[++i]);
            } else if (arg == "-d" && i + 1 < argc) {
                delaiMs = std::stoi(argv[++i]);
            } else if (arg == "-s") {
                silencieux = true;
            } else if (arg == "-t") {
                torique = true;
            } else if (arg == "-o" && i + 1 < argc) {
                frequenceObstacles = std::stoi(argv[++i]);
            } else {
                std::cerr << "Option inconnue : " << arg << "\n";
                afficherAide(argv[0]);
                return 1;
            }
        }
    }

    RegleConway regle;

    Grille grille(lignes, colonnes, &regle, torique);
    grille.creerCellules();
    grille.lierVoisins();
    grille.initialiserAleatoire();

    if (frequenceObstacles > 0) {
        grille.ajouterObstaclesAleatoires(frequenceObstacles);
    }

    Simulation sim(&grille);

    std::unique_ptr<Mode> mode;
    if (modeChoisi == "console") {
        mode = std::make_unique<ModeConsole>(sim, prefixeSortie, nbIterations, silencieux, delaiMs);
    } else if (modeChoisi == "interactif") {
        mode = std::make_unique<ModeConsoleInteractif>(sim);
    } else {
        mode = std::make_unique<ModeGraphique>(sim);
    }

    mode->executer();

    return 0;
}

#include "grille.h"
#include "cellulejeu.h"
#include "regle.h"
#include "celluleobstacle.h"

#include <cstdlib>

Grille::Grille(
    int lignes,
    int colonnes,
    Regle* regle)
    : nbLignes(lignes),
      nbColonnes(colonnes),
      regle(regle)
{
    creerCellules();
    lierVoisins();
}

Grille::~Grille()
{
    for(auto& ligne : cellules)
    {
        for(auto cellule : ligne)
        {
            delete cellule;
        }
    }
}

void Grille::creerCellules()
{
    cellules.resize(nbLignes);
    for(int i=0;i<nbLignes;i++)
{
    for(int j=0;j<nbColonnes;j++)
    {

if(rand() % 50 == 0)

        {
            cellules[i].push_back(
                new CelluleObstacle(
                    i,
                    j,
                    true
                )
            );
        }
        else
        {
            cellules[i].push_back(
                new CelluleJeu(
                    i,
                    j,
                    regle
                )
            );
        }
    }
}
}
void Grille::initialiserAleatoire()
{
    for(auto& ligne : cellules)
    {
        for(auto cellule : ligne)
        {
            if(rand()%4==0)
            {
                cellule->naitre();
            }
            else
            {
                cellule->mourir();
            }
        }
    }
}

void Grille::vider()
{
    for(auto& ligne : cellules)
    {
        for(auto cellule : ligne)
        {
            cellule->mourir();
        }
    }
}

void Grille::lierVoisins()
{
    
    for(int i = 0; i < nbLignes; i++)
    {
        for(int j = 0; j < nbColonnes; j++)
        {
            CelluleJeu* celluleCourante =
                dynamic_cast<CelluleJeu*>(
                    cellules[i][j]
                );

            if(celluleCourante == nullptr)
            {
                continue;
            }

            for(int di = -1; di <= 1; di++)
            {
                for(int dj = -1; dj <= 1; dj++)
                {
                    if(di == 0 && dj == 0)
                    {
                        continue;
                    }

                    int ni =
                        (i + di + nbLignes)
                        % nbLignes;

                    int nj =
                        (j + dj + nbColonnes)
                        % nbColonnes;

                    CelluleJeu* voisin =
                        dynamic_cast<CelluleJeu*>(
                            cellules[ni][nj]
                        );

                    if(voisin != nullptr)
                    {
                        celluleCourante
                            ->getVoisinage()
                            .ajouterVoisin(
                                voisin
                            );
                    }
                }
            }
        }
    }
}


void Grille::prochaineGeneration()
{
    for(auto& ligne : cellules)
    {
        for(auto cellule : ligne)
        {
            cellule->calculerEtatSuivant();
        }
    }

    for(auto& ligne : cellules)
    {
        for(auto cellule : ligne)
        {
            cellule->appliquerEtatSuivant();
        }
    }
}

Cellule*
Grille::obtenirCellule(
    int ligne,
    int colonne)
{
    return cellules[ligne][colonne];
}

std::vector<
    std::vector<Cellule*>
>& Grille::getCellules()
{
    return cellules;
}

int Grille::getNbLignes() const
{
    return nbLignes;
}

int Grille::getNbColonnes() const
{
    return nbColonnes;
}
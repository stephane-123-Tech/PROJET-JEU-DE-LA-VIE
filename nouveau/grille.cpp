#include "grille.h"
#include "cellulejeu.h"
#include "regle.h"

#include <cstdlib>
#include <ctime>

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

void Grille::initialiserAleatoire()
{
    srand(time(nullptr));

    for(auto& ligne : cellules)
    {
        for(auto cellule : ligne)
        {
            if(rand()%4==0)
            {
                cellule->naitre();
            }
        }
    }
}

void Grille::lierVoisins()
{
    for(int i=0;i<nbLignes;i++)
    {
        for(int j=0;j<nbColonnes;j++)
        {
            for(int di=-1;di<=1;di++)
            {
                for(int dj=-1;dj<=1;dj++)
                {
                    if(di==0 && dj==0)
                        continue;

                    int ni=i+di;
                    int nj=j+dj;

                    if(ni>=0 &&
                       ni<nbLignes &&
                       nj>=0 &&
                       nj<nbColonnes)
                    {
                        cellules[i][j]
                            ->getVoisinage()
                            .ajouterVoisin(
                                cellules[ni][nj]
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

CelluleJeu*
Grille::obtenirCellule(
    int ligne,
    int colonne)
{
    return cellules[ligne][colonne];
}

std::vector<
    std::vector<CelluleJeu*>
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
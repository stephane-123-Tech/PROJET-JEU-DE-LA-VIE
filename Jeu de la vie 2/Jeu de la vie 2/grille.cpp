#include "grille.h"
#include "cellulejeu.h"
#include "regle.h"
#include "celluleobstacle.h"

#include <cstdlib>
#include <stdexcept>

Grille::Grille(
    int lignes,
    int colonnes,
    Regle* regle,
    bool torique)
    : nbLignes(lignes),
      nbColonnes(colonnes),
      regle(regle),
      torique(torique)
{
    if(lignes <= 0 || colonnes <= 0)
    {
        throw std::invalid_argument(
            "La grille doit avoir au moins une ligne et une colonne");
    }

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
    cellules.assign(nbLignes, std::vector<Cellule*>());

    for(int i = 0; i < nbLignes; i++)
    {
        for(int j = 0; j < nbColonnes; j++)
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
    for(auto& ligne : cellules)
    {
        for(auto cellule : ligne)
        {
            if(rand() % 4 == 0)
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

            // Un obstacle n'a pas de voisinage : il ne change pas
            if(celluleCourante == nullptr)
            {
                continue;
            }

            celluleCourante->getVoisinage().vider();

            for(int di = -1; di <= 1; di++)
            {
                for(int dj = -1; dj <= 1; dj++)
                {
                    if(di == 0 && dj == 0)
                    {
                        continue;
                    }

                    int ni = i + di;
                    int nj = j + dj;

                    if(torique)
                    {
                        ni = (ni + nbLignes) % nbLignes;
                        nj = (nj + nbColonnes) % nbColonnes;
                    }
                    else if(ni < 0 || ni >= nbLignes
                            || nj < 0 || nj >= nbColonnes)
                    {
                        continue;
                    }

                    Cellule* voisin = cellules[ni][nj];

                    // Evite de compter la cellule elle-meme ou deux fois
                    // le meme voisin sur les tres petites grilles toriques
                    if(voisin == celluleCourante
                       || celluleCourante->getVoisinage()
                              .possedeVoisin(voisin))
                    {
                        continue;
                    }

                    celluleCourante
                        ->getVoisinage()
                        .ajouterVoisin(voisin);
                }
            }
        }
    }
}

void Grille::remplacerParObstacle(
    int ligne,
    int colonne,
    bool vivant)
{
    Cellule*& emplacement =
        cellules.at(ligne).at(colonne);

    delete emplacement;

    emplacement =
        new CelluleObstacle(ligne, colonne, vivant);
}

void Grille::ajouterObstaclesAleatoires(int unSur)
{
    if(unSur <= 0)
    {
        return;
    }

    for(int i = 0; i < nbLignes; i++)
    {
        for(int j = 0; j < nbColonnes; j++)
        {
            if(rand() % unSur == 0)
            {
                remplacerParObstacle(i, j, true);
            }
        }
    }

    lierVoisins();
}

bool Grille::prochaineGeneration()
{
    for(auto& ligne : cellules)
    {
        for(auto cellule : ligne)
        {
            cellule->calculerEtatSuivant();
        }
    }

    bool aChange = false;

    for(auto& ligne : cellules)
    {
        for(auto cellule : ligne)
        {
            if(cellule->aChange())
            {
                aChange = true;
            }

            cellule->appliquerEtatSuivant();
        }
    }

    return aChange;
}

Cellule*
Grille::obtenirCellule(
    int ligne,
    int colonne) const
{
    return cellules.at(ligne).at(colonne);
}

bool Grille::estEgale(const Grille& autre) const
{
    if(nbLignes != autre.nbLignes
       || nbColonnes != autre.nbColonnes)
    {
        return false;
    }

    for(int i = 0; i < nbLignes; i++)
    {
        for(int j = 0; j < nbColonnes; j++)
        {
            if(cellules[i][j]->estVivante()
               != autre.cellules[i][j]->estVivante())
            {
                return false;
            }
        }
    }

    return true;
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

bool Grille::estTorique() const
{
    return torique;
}

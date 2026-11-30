#include "grille.h"

grille::grille(int lignes, int colonnes)
{
    nbLignes = lignes;
    nbColonnes = colonnes;
    generation = 0;

    CreerCellules();
    LierVoisins();
}

void grille::CreerCellules()
{
    cellules.clear();

    for(int i = 0; i < nbLignes; i++)
    {
        std::vector<cellulejeu> ligne;

        for(int j = 0; j < nbColonnes; j++)
        {
            ligne.push_back(
                cellulejeu(i, j, false)
            );
        }

        cellules.push_back(ligne);
    }

    cellules[10][10].naitre();
    cellules[10][11].naitre();
    cellules[10][12].naitre();
    cellules[11][10].naitre();
    cellules[12][11].naitre();
}

void grille::LierVoisins()
{
    for(int i = 0; i < nbLignes; i++)
    {
        for(int j = 0; j < nbColonnes; j++)
        {
            for(int di = -1; di <= 1; di++)
            {
                for(int dj = -1; dj <= 1; dj++)
                {
                    if(di == 0 && dj == 0)
                        continue;

                    int ni = i + di;
                    int nj = j + dj;

                    if(ni >= 0 &&
                       ni < nbLignes &&
                       nj >= 0 &&
                       nj < nbColonnes)
                    {
                        cellules[i][j].ajouterVoisin(
                            &cellules[ni][nj]
                        );
                    }
                }
            }
        }
    }
}

void grille::Afficher()
{
}

void grille::ProchaineGeneration()
{
    for(auto& ligne : cellules)
    {
        for(auto& cellule : ligne)
        {
            cellule.calculerEtatSuivant();
        }
    }

    for(auto& ligne : cellules)
    {
        for(auto& cellule : ligne)
        {
            cellule.appliquerEtatSuivant();
        }
    }

    generation++;
}

std::vector<std::vector<cellulejeu>>&
grille::getCellules()
{
    return cellules;
}

int grille::getNbLignes() const
{
    return nbLignes;
}

int grille::getNbColonnes() const
{
    return nbColonnes;
}

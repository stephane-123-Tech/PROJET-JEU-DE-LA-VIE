#include <iostream>
#include <vector>
#include "personnage.cpp"
#include "guerrier.cpp"
#include "archer.cpp"
#include "mage.cpp"
#include "dragon.cpp"
#include "gobelin.cpp"
#include "troll.cpp"
using namespace std;

int main()
{

    guerrier guerrier{12,8,4,"Arthur"};
    archer archer{10,6,3,"Legolas"};
    mage mage{8,10,5,"Merlin"};

    dragon dragon{20,12,6};
    gobelin gobelin{6,4,2};
    troll troll{18,9,5};

    vector<personnage*> combattants;

    combattants.push_back(&guerrier);
    combattants.push_back(&archer);
    combattants.push_back(&mage);
    combattants.push_back(&dragon);
    combattants.push_back(&gobelin);
    combattants.push_back(&troll);

    cout << "Etat initial :" << endl;

    for (personnage *p : combattants)
    {
        p->affiche();
    }

    cout << endl
         << "Le combat commence !" << endl;

    int degats;

    degats = combattants[0]->attaque();
    combattants[3]->subitDegats(degats);

    degats = combattants[3]->attaque();
    combattants[0]->subitDegats(degats);

    degats = combattants[1]->attaque();
    combattants[4]->subitDegats(degats);

    degats = combattants[4]->attaque();
    combattants[1]->subitDegats(degats);

    degats = combattants[2]->attaque();
    combattants[5]->subitDegats(degats);

    degats = combattants[5]->attaque();
    combattants[2]->subitDegats(degats);

    cout << endl
         << "Etat final :" << endl;

    for (int i = 0; i < 6; i++)
    {
        combattants[i]->affiche();
    }

    return 0;
}
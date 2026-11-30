#include <iostream>
#include <string>

using namespace std;

class personnage {
    protected:
        int vie;
        int force;
        int defense;
    public:
        personnage(int v, int f, int d) : vie(v), force(f), defense(d) {}
        virtual int attaque() = 0;
        virtual void affiche() = 0;
        virtual void subitDegats(int degats) {
            vie -= degats;
        }
};
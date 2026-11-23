#include <iostream>
#include <string>

using namespace std;

class troll : public personnage {
    public:
        troll(int v, int f, int d) : personnage(v, f, d) {}
        int attaque() override {
            return force;
        }
        void affiche() override {
            cout << "Troll : Vie = " << vie << ", Force = " << force << ", Defense = " << defense << endl;
        }
};
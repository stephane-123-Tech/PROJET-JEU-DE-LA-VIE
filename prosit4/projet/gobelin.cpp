#include <iostream>
#include <string>

using namespace std;

class gobelin : public personnage {
    public:
        gobelin(int v, int f, int d) : personnage(v, f, d) {}
        int attaque() override {
            return force;
        }
        void affiche() override {
            cout << "Gobelin : Vie = " << vie << ", Force = " << force << ", Defense = " << defense << endl;
        }
};
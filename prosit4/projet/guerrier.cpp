#include <iostream>
#include <string>

using namespace std;

class guerrier : public personnage {
    private:
        string nom;
    public:
        guerrier(int v, int f, int d, string n) : personnage(v, f, d), nom(n) {}
        int attaque() override {
            return force*2; // Les guerriers infligent le double de leur force en attaque
        }
        void affiche() override {
            cout << "Guerrier " << nom << " : Vie = " << vie << ", Force = " << force << ", Defense = " << defense << endl;
        }
};
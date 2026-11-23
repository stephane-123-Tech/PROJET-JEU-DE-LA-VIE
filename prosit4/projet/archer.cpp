#include <iostream>
#include <string>

using namespace std;
class archer : public personnage {
    private:
        string nom;
    public:
        archer(int v, int f, int d, string n) : personnage(v, f, d), nom(n) {}
        int attaque() override {
            return force;
        }
        void affiche() override {
            cout << "Archer " << nom << " : Vie = " << vie << ", Force = " << force << ", Defense = " << defense << endl;
        }
};
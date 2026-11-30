#include <iostream>
#include <string>

using namespace std;

class mage : public personnage
{
private:
    string nom;
public:
    mage(int v, int f, int d, string n) : personnage(v, f, d), nom(n) {}
    int attaque() override {
        return force;
    }
    void affiche() override {
        cout << "Mage " << nom << " : Vie = " << vie << ", Force = " << force << ", Defense = " << defense << endl;
    }
};
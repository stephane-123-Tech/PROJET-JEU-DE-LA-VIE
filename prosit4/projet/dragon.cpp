#include <iostream>
#include <string>

using namespace std;

class dragon : public personnage {
    public:
        dragon(int v, int f, int d) : personnage(v, f, d) {}
        int attaque() override {
            return force;
        }
        void affiche() override {
            cout << "Dragon : Vie = " << vie << ", Force = " << force << ", Defense = " << defense << endl;
        }
};
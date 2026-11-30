#include <iostream>
using namespace std;

class Creature {
private:
    string name;
public:
    Creature() {} // Constructeur par défaut sans paramètre
    Creature(const Creature &c) {
        this ->name = c.name;
        // Constructeur par copie
        cout << "A creature has been duplicated" << endl;
    }
    ~Creature() {
        // Destructeur
        cout << "A Creature has been destroyed" << endl;
    }
};
void foo(Creature c) {
    cout << "foo" << endl;
}

int main(int argc, char const *argv[])
{
    Creature ogre;
    Creature shrek = ogre;
    cout << "before foo" << endl;
    foo(shrek);
    cout << "after foo" << endl;
    return 0;
}
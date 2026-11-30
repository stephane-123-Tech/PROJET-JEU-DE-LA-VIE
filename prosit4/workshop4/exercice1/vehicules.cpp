#include <iostream>

class Vehicule {
private:
    std::string marque;
    std::string type;
public:
    Vehicule() : marque(""), type("") {}
    Vehicule(const std::string& m, const std::string& t) : marque(m), type(t) {}
    void afficher() const {
        std::cout << "Marque: " << marque << ", Type: " << type << std::endl;
    }
    virtual void accelerer() = 0;
};

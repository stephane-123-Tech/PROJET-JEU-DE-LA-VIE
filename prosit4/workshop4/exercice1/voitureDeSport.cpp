#include <iostream>

class voitureDeSport : public Voiture  {
    
    public:
        voitureDeSport() : Voiture("", 0), vitesseMax(200), vitesse(0), acceleration(8) {}
        voitureDeSport(const std::string& m, int vMax, int v) : Voiture(m, vMax, v) {}
        void accelerer() override {
            if (vitesse < vitesseMax) {
                if (acceleration < 8) {
                    vitesse += acceleration;
                } else {
                    acceleration = 8;
                    std :: cout << "L'acceleration ne peut pas depasser 8" << std::endl;
                }
                vitesse += acceleration;
                if (vitesse > vitesseMax) {
                    vitesse = vitesseMax;
                }
                std::cout << "La voiture de sport accelere. Vitesse actuelle: " << vitesse << " km/h" << std::endl;
            } else {
                std::cout << "La voiture de sport a atteint sa vitesse maximale de " << vitesseMax << " km/h" << std::endl;
            }
        }
        virtual void initialiser() {
            this->vitesse = vit;
            this->vitesseMax = vmax<= 200 ? vitesseMax : 200;
            this->acceleration = acc<= 8 ? acceleration : 8;
        }
};
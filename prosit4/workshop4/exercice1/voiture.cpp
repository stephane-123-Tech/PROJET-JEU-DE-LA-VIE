#include <iostream>
#include "voiture.h"

int voiture::nombreDojet = 0;

voiture::voiture() {
    initialiser(100, 3);
    this->vitesse = 0;
    voiture::nombreDojet++;
}

void voiture::voiture(int vitesseMax, int acceleration) {
    initialiser(vitesseMax, acceleration);
    this->vitesse = 0;
    voiture::nombreDojet++;
}

void voiture::accelerer() {
    while (vitesse < vitesseMax) {
        if (vitesse + acceleration <= vitesseMax) {
            vitesse += acceleration;
        } else {
            vitesse = vitesseMax;
        }
        std::cout << "La voiture accelere. Vitesse actuelle: " << vitesse << " km/h" << std::endl;
    } else {
        std::cout << "La voiture a atteint sa vitesse maximale de " << vitesseMax << " km/h" << std::endl;
    }
}

    if (vitesse > vitesseMax) {
            vitesse = vitesseMax;
        }

void voiture::initialiser(int vitesseMax, int acceleration) {
   if (vitesseMax > 100 || vitesseMax < 0) {
        this->vitesseMax = 100;
    } else {
        this->vitesseMax = vitesseMax;
    }

    if (acceleration > 3 || acceleration <= 0) {
        this->acceleration = 3;
    } else {
        this->acceleration = acceleration;
    }
}

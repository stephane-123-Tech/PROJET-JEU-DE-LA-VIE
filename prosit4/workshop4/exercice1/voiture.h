#pragma once

class voiture {
    protected:
        int vitesse;
        int vitesseMax;
        int acceleration;
        static int nombreDojet;
    public:
        voiture() ;
        voiture(int vitesseMax, int acceleration); 
        void accelerer();
        void initialiser(int vitesseMax, int acceleration);
        void infos();         
}
}
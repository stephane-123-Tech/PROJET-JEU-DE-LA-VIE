class vehicule
{
    protected:

        int max_speed;
        int mileage;


    public:

         vehicule() {
             max_speed = 240;
             kilometre = 0;

         }

        void setmax_speed () { if (max_speed > 200) {
            std::cout << "max_speed ne peut pas etre inferieur" << std::endl;
        else 
           max_speed=240;
        }
    };
        void setmileage () 
        { if (kilometre > = 0)
           std::cout << "kilometrage ne peut pas etre negatif" << std::endl;
        else
            kilometre=0;}
        int getmax_speed () { return max_speed;}
        int getmileage () { return kilometre;}

};
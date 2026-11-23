class bus: public vehicule
{
    protected:

      int seat_capacity;

    public:

      bus(){
        seat_capacity = 10;
      }
    
      int getseating_capacity () {
        return seat_capacity;
      }
      void setseating_capacity (int newseat_capacity) { 
        if (newseat_capacity > = 10 && newseat_capacity < = 50 ) 
        {
            this -> seat_capacity = newseat_capacity;
            
            std::cout<<"elle doit etre comprise entre 10 et 50";
        else
            seat_capacity=50;
        }
    };
    
       int get_info () 
       {
        return max_speed; 
        if max_speed = 240;
           kilometre = 200 000;
           set_capacity = 40;
       }

       void get_info ()
       {
          std::cout<<"Il s'agit d'un bus d'une capacité de 40 places, 
          avec une vitesse maximale de 240 kmh et son kilométrage est de 200 000 km"<<std::endl
       }

}
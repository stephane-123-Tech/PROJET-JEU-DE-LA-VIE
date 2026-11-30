#include <string>
class schoolbus: public bus
{
    private:

    std::string school_name;

    public:

    schoolbus(std::string sn) {

        school_name=sn;
    }

    std::string getschoolname() {

        return school_name;
    }

    void setschoolname(std::string sn) {
        school_name = sn;
    }

};

static int countbigbus(schoolbus t[]){
    int cpt=0;
    int taille = sizeof(t)/sizeof(schoolbus);
    for(int i=0; i<taille; i++){
        buscourant=t[i];
        if(buscourant.getseating_capacity()>=40 && buscourant.getmileage()<200000)
        {
            cpt++;
        }
    }
}
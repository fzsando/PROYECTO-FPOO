#ifndef VEHICULO_H
#define VEHICULO_H
#include <string>

class Vehiculo {
    private: 
        int capacidad, orientacion; //up=1, down=2, left=3, right=4
        std::string color;
        double posX, posY;
        
    public: 
        virtual int getCapacidad () const=0;
        double getPositionX();
        double getPositionY();
        std::string getColor();
        int getOrientacion();

        void mover(bool confirmacion);
        bool puedeMover();
        bool estaLleno();
};

#endif 
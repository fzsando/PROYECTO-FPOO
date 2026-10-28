#ifndef VEHICULO_H
#define VEHICULO_H
#include <string>
#include "Pasajero.h"

class Vehiculo {
    private: 
        int capacidad, orientacion; //up=1, down=2, left=3, right=4
        std::string color;
        double posX, posY, largo, ancho;
        
    public: 
        void mover(bool confirmacion);
        bool puedeMover();
        bool estaLleno();
       
};

#endif 
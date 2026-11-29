#ifndef CARRO_H
#define CARRO_H
#include <iostream>
#include "Vehiculo.h"

class Carro : public Vehiculo {

    public:
        int getCapacidad () const override;
        Carro(int _orientacion, std::string _color, double _posX, double _posY);
     
};
#endif 

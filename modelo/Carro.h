#ifndef CARRO_H
#define CARRO_H
#include <iostream>
#include "Vehiculo.h"

class Carro : public Vehiculo {
    private: 
        const double largo=2;//tamaño de este objeto 2 celdas
        const double ancho=1;
    public:
        int getCapacidad () const override;
        Carro(int _orientacion, std::string _color, double _posX, double _posY);
     
};
#endif 

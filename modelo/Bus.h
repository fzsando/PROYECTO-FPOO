#ifndef BUS_H
#define BUS_H
#include "Vehiculo.h"

class Bus : public Vehiculo {
    private: 
        const double largo=3;
        const double ancho=1;//tamaño de este objeto 3 celdas

    public:
        int getCapacidad () const override;
        Bus(int _orientacion, std::string _color, double _posX, double _posY);
};
#endif 
#ifndef BUS_H
#define BUS_H
#include "Vehiculo.h"

class Bus : public Vehiculo {

    public:
        int getCapacidad () const override;
        Bus(int _orientacion, std::string _color, double _posX, double _posY);
};
#endif 
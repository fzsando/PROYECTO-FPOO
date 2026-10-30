#include "Bus.h"


int Bus::getCapacidad() const{
    return 40;
}

Bus::Bus(int _orientacion, std::string _color, double _posX, double _posY):
    Vehiculo(_orientacion, _color, _posX, _posY, 3, 1){}

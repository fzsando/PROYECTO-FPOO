#include "Bus.h"

Bus::Bus(int _orientacion, std::string _color, double _posX, double _posY,
         int _capacidad, int _id):
    Vehiculo(_orientacion, _color, _posX, _posY, 3, 1,
             _capacidad > 0 ? _capacidad : CAPACIDAD_POR_DEFECTO, _id){}

std::string Bus::getTipo() const{
    return "BUS";
}

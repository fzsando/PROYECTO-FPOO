#include "Bus.h"

Bus::Bus(int _orientacion, std::string _color, int _posX, int _posY,
         int _capacidad, int _id)
    : Vehiculo(_orientacion, _color, _posX, _posY, 3, 1, _id,
               (_capacidad > 0 ? _capacidad : CAPACIDAD_POR_DEFECTO)) {}

std::string Bus::getTipo() const {
    return "BUS";
}
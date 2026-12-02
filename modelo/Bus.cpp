#include "Bus.h"

Bus::Bus(int _orientacion, std::string _color, int _posX, int _posY, int _id):
    Vehiculo(_orientacion, _color, _posX, _posY, 3, 1, _id, 40){}

std::string Bus::getTipo() const{
    return "BUS";
}

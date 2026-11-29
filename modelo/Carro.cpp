#include "Carro.h"

Carro::Carro(int _orientacion, std::string _color, double _posX, double _posY,
             int _capacidad, int _id):
    Vehiculo(_orientacion, _color, _posX, _posY, 2, 1,
             _capacidad > 0 ? _capacidad : CAPACIDAD_POR_DEFECTO, _id){}

std::string Carro::getTipo() const{
    return "CARRO";
}

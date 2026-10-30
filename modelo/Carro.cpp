#include "Carro.h"

int Carro::getCapacidad() const{
    return 16;
}

Carro::Carro(int _orientacion, std::string _color, double _posX, double _posY):
    Vehiculo(_orientacion, _color, _posX, _posY, 2, 1){}

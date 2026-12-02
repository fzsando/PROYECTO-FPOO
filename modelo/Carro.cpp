#include "Carro.h"

Carro::Carro(int _orientacion, std::string _color, int _posX, int _posY, int _id):
    Vehiculo(_orientacion, _color, _posX, _posY, 2, 1, _id, 16){}

std::string Carro::getTipo() const{
    return "CARRO";
}

#ifndef CARRO_H
#define CARRO_H
#include <iostream>
#include "Vehiculo.h"

/** @class Carro
 *  @brief Vehiculo pequeno: ocupa 2 celdas de largo y 1 de ancho. */
class Carro : public Vehiculo {

    public:
        static const int CAPACIDAD_POR_DEFECTO = 16;

        Carro(int _orientacion, std::string _color, int _posX, int _posY, int _capacidad = CAPACIDAD_POR_DEFECTO, int _id = 0);
        std::string getTipo() const override;
};
#endif

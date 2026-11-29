#ifndef BUS_H
#define BUS_H
#include "Vehiculo.h"

/** @class Bus
 *  @brief Vehiculo mediano o grande: ocupa 3 celdas de largo y 1 de ancho. */
class Bus : public Vehiculo {

    public:
        /** @brief Capacidad que se usa si el nivel no indica una valida. */
        static const int CAPACIDAD_POR_DEFECTO = 40;

        Bus(int _orientacion, std::string _color, double _posX, double _posY,
            int _capacidad = CAPACIDAD_POR_DEFECTO, int _id = 0);
        std::string getTipo() const override;
};
#endif

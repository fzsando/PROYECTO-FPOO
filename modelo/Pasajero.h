#ifndef PASAJERO_H
#define PASAJERO_H

#include <string>
using namespace std;

/**
 * @file Pasajero.h
 * @brief Pasajero que espera para abordar un vehiculo.
 */

/**
 * @class Pasajero
 * @brief Guarda unicamente el color del pasajero.
 *
 * Un pasajero con color "" es el pasajero vacio (centinela): representa un
 * puesto libre en la FilaRotatoria o "no hay pasajero" cuando una fila esta
 * vacia. Asi las filas nunca devuelven punteros nulos.
 */
class Pasajero {
private:
    string color; ///< color del pasajero ("" = pasajero vacio)

public:
    /**
     * @brief Crea un pasajero.
     * @param color color del pasajero; "" crea el pasajero vacio.
     */
    Pasajero(string color = "");

    /** @brief Devuelve el color del pasajero ("" si es el vacio). */
    string getColor() const;

    /** @brief Indica si es el pasajero vacio (sin color). */
    bool esVacio() const;
};

#endif

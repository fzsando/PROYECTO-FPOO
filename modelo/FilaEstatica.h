#ifndef FILAESTATICA_H
#define FILAESTATICA_H

#include <queue>
#include "Pasajero.h"
using namespace std;

/**
 * @file FilaEstatica.h
 * @brief Fila de pasajeros que no rota.
 */

/**
 * @class FilaEstatica
 * @brief Secuencia completa de pasajeros en el orden exacto del nivel.
 *
 * Solo se puede sacar el primer pasajero (cola FIFO). Nunca rota.
 */
class FilaEstatica {
private:
    queue<Pasajero> pasajeros; ///< pasajeros en orden de salida

public:
    /** @brief Agrega un pasajero al final de la fila. */
    void agregarPasajero(Pasajero pasajero);

    /**
     * @brief Saca y devuelve el primer pasajero.
     * @return el primer pasajero, o el pasajero vacio si la fila esta vacia.
     */
    Pasajero sacarPrimerPasajero();

    /** @brief Indica si no queda ningun pasajero. */
    bool estaVacia() const;

    /** @brief Cantidad de pasajeros que siguen esperando. */
    int cantidad() const;
};

#endif

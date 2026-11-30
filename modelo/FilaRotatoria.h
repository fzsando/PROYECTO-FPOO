#ifndef FILAROTATORIA_H
#define FILAROTATORIA_H

#include <vector>
#include "Pasajero.h"
using namespace std;

/**
 * @file FilaRotatoria.h
 * @brief Fila circular de capacidad fija con posicion de embarque.
 */

/**
 * @class FilaRotatoria
 * @brief Estructura circular de capacidad fija que gira una posicion a la vez.
 *
 * Cada puesto guarda un Pasajero; un puesto libre guarda el pasajero vacio.
 * Frente a las zonas de parqueo hay una posicion de embarque: el pasajero de
 * ese puesto es el unico que puede abordar. Al girar cambia el puesto que
 * esta en embarque, no se mueven los pasajeros.
 */
class FilaRotatoria {
private:
    vector<Pasajero> pasajeros; ///< un puesto por posicion ("" = libre)
    int capacidad;              ///< numero fijo de puestos
    int cantidad;               ///< puestos ocupados
    int posicionEmbarque;       ///< indice del puesto en embarque

public:
    /**
     * @brief Crea la fila con todos los puestos libres.
     * @param capacidad numero de puestos; si es <= 0 queda en 0.
     */
    FilaRotatoria(int capacidad);

    /** @brief Colores de todos los puestos, en orden ("" = libre). */
    vector<string> colores() const;
    /** @brief Indice del puesto que esta en la posicion de embarque. */
    int getPosicionEmbarque() const;
    /** @brief Numero fijo de puestos. */
    int getCapacidad() const;
    /** @brief Cantidad de puestos ocupados. */
    int getCantidad() const;

    /** @brief Gira una posicion: el siguiente puesto pasa a embarque. */
    void rotar();
    /** @brief Pasajero del puesto en embarque (vacio si esta libre). */
    Pasajero pasajeroEnEmbarque() const;
    /**
     * @brief Saca al pasajero del puesto en embarque y deja el puesto libre.
     * @return el pasajero, o el vacio si el puesto ya estaba libre.
     */
    Pasajero sacarPasajeroEnEmbarque();
    /**
     * @brief Pone un pasajero en el primer puesto libre, empezando por el de embarque.
     * @return false si la fila esta llena o el pasajero es vacio.
     */
    bool agregarPasajero(Pasajero pasajero);
    /** @brief Indica si todos los puestos estan ocupados. */
    bool estaLlena() const;
    /** @brief Indica si todos los puestos estan libres. */
    bool estaVacia() const;
};

#endif

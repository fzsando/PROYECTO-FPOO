#ifndef CICLOABORDAJE_H
#define CICLOABORDAJE_H

#include <functional>
#include <vector>
#include "../modelo/FilaEstatica.h"
#include "../modelo/FilaRotatoria.h"
#include "../modelo/GestorParqueo.h"
#include "../modelo/Vehiculo.h"

/**
 * @file CicloAbordaje.h
 * @brief Regla del juego: como suben los pasajeros a los vehiculos estacionados.
 */

/**
 * @struct ResultadoAbordaje
 * @brief Resumen de una ejecucion del ciclo de abordaje.
 */
struct ResultadoAbordaje {
    int abordaron = 0;                 ///< pasajeros que subieron en este ciclo
    int giros = 0;                     ///< veces que giro la fila rotatoria
    std::vector<Vehiculo*> despachados; ///< vehiculos que se llenaron y dejaron su zona
};

/**
 * @class CicloAbordaje
 * @brief Ejecuta el ciclo automatico de abordaje y consulta victoria y bloqueo.
 *
 * No guarda estado: recibe las filas y el parqueo en cada llamada. Asi se
 * puede probar sin consola ni graficos y el Controlador solo la usa.
 *
 * Ciclo (cada vez que un vehiculo llega a una zona):
 *  1. Si el pasajero en embarque tiene un vehiculo estacionado de su color
 *     con asientos libres, aborda y el primero de la fila estatica ocupa el
 *     puesto libre.
 *  2. Si no, la fila rotatoria gira una posicion.
 *  3. Se repite hasta que ningun pasajero de la rotatoria pueda abordar.
 * Cuando un vehiculo se llena, deja su zona libre.
 */
class CicloAbordaje {
public:
    /** @brief Funcion que se llama despues de cada cambio (abordaje, giro o despacho). */
    typedef std::function<void()> AlCambiar;

    /**
     * @brief Llena la fila rotatoria con los primeros pasajeros de la estatica
     *        hasta su capacidad (se usa al iniciar el nivel).
     */
    void llenarRotatoria(FilaEstatica& estatica, FilaRotatoria& rotatoria) const;

    /**
     * @brief Ejecuta el ciclo de abordaje completo.
     * @param alCambiar opcional: la vista lo usa para dibujar cada paso.
     * @return pasajeros que abordaron, giros y vehiculos despachados. Los
     *         vehiculos despachados ya salieron de su zona; quien los
     *         recibe decide si los borra.
     */
    ResultadoAbordaje ejecutar(FilaEstatica& estatica, FilaRotatoria& rotatoria,
                               GestorParqueo& parqueo,
                               const AlCambiar& alCambiar = nullptr) const;

    /** @brief Indica si algun pasajero de la rotatoria tiene vehiculo de su color con asientos. */
    bool puedeAbordarAlguno(const FilaRotatoria& rotatoria,
                            const GestorParqueo& parqueo) const;

    /** @brief Victoria: ya no queda ningun pasajero en ninguna de las dos filas. */
    bool hayVictoria(const FilaEstatica& estatica,
                     const FilaRotatoria& rotatoria) const;

    /** @brief Derrota: las 4 zonas ocupadas y nadie de la rotatoria puede abordar. */
    bool hayBloqueo(const FilaRotatoria& rotatoria,
                    const GestorParqueo& parqueo) const;
};

#endif

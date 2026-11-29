#ifndef GESTORPARQUEO_H
#define GESTORPARQUEO_H

#include <string>
#include "ZonaParqueo.h"

class Vehiculo;

/**
 * @file GestorParqueo.h
 * @brief Administra las 4 zonas de parqueo del tablero.
 */

/**
 * @class GestorParqueo
 * @brief Maneja el conjunto de zonas de parqueo (siempre son 4).
 *
 * Responde preguntas que ninguna zona sola puede responder: si queda una
 * libre, si estan todas ocupadas o que vehiculo estacionado puede recibir a
 * un pasajero de cierto color. Asi el Controlador no recorre las zonas.
 */
class GestorParqueo {
public:
    /** @brief Numero de zonas de parqueo del juego. */
    static const int NUM_ZONAS = 4;

private:
    ZonaParqueo zonas[NUM_ZONAS]; ///< zonas numeradas de 1 a NUM_ZONAS

public:
    /** @brief Crea las 4 zonas libres, numeradas de 1 a 4. */
    GestorParqueo();

    /** @brief Indica si hay al menos una zona libre. */
    bool hayZonaLibre() const;
    /** @brief Indica si las 4 zonas estan ocupadas. */
    bool todasOcupadas() const;
    /** @brief Cantidad de zonas ocupadas. */
    int cantidadOcupadas() const;

    /**
     * @brief Estaciona un vehiculo en la primera zona libre.
     * @return false si no hay zona libre o el vehiculo es nullptr.
     */
    bool estacionar(Vehiculo* v);
    /**
     * @brief Libera la zona que ocupa el vehiculo.
     * @return false si el vehiculo no estaba estacionado.
     */
    bool liberar(const Vehiculo* v);

    /**
     * @brief Busca un vehiculo estacionado del color dado con asientos libres.
     * @return el vehiculo, o nullptr si ninguno puede recibir ese color.
     */
    Vehiculo* buscarVehiculoParaColor(const std::string& color) const;
    /** @brief Indica si algun vehiculo estacionado tiene asientos libres. */
    bool hayVehiculoConAsientos() const;

    /** @brief Acceso a las zonas (arreglo de NUM_ZONAS), para mostrarlas en la vista. */
    ZonaParqueo* getZonas();
    /** @brief Acceso de solo lectura a las zonas. */
    const ZonaParqueo* getZonas() const;
};

#endif

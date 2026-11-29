#ifndef ZONAPARQUEO_H
#define ZONAPARQUEO_H

class Vehiculo;

/**
 * @file ZonaParqueo.h
 * @brief Un puesto de parqueo donde un vehiculo recoge pasajeros.
 */

/**
 * @class ZonaParqueo
 * @brief Un solo puesto de parqueo: libre u ocupado por un vehiculo.
 *
 * No es duena del vehiculo: solo guarda su direccion mientras esta estacionado.
 */
class ZonaParqueo {
private:
    int numero;         ///< numero de la zona (1 a 4 en el juego)
    Vehiculo* vehiculo; ///< vehiculo estacionado (nullptr si esta libre)

public:
    /** @brief Crea una zona libre con el numero dado. */
    ZonaParqueo(int numero = 0);

    /** @brief Indica si la zona esta libre. */
    bool estaLibre() const;
    /**
     * @brief Estaciona un vehiculo.
     * @return false si la zona ya esta ocupada o el vehiculo es nullptr.
     */
    bool ocupar(Vehiculo* v);
    /** @brief Deja la zona libre (no destruye el vehiculo). */
    void liberar();
    /** @brief Vehiculo estacionado, o nullptr si esta libre. */
    Vehiculo* getVehiculo() const;
    /** @brief Numero de la zona. */
    int getNumero() const;
};

#endif

#ifndef VEHICULO_H
#define VEHICULO_H
#include <string>
#include "Pasajero.h"

/**
 * @file Vehiculo.h
 * @brief Clase base abstracta de carros y buses.
 */

/**
 * @class Vehiculo
 * @brief Datos comunes de un vehiculo: posicion, orientacion, color, id y pasajeros a bordo.
 *
 * Es abstracta: cada hija (Carro, Bus) indica su tipo con getTipo(). La
 * capacidad ya no esta fija en la clase: llega desde el archivo de nivel.
 */
class Vehiculo {
    private:
        // orientacion: up=1, down=2, left=3, right=4
        int id;
        int orientacion;
        std::string color;
        int posX, posY;
        int largo, ancho;
        int capacidad;  ///< asientos totales
        int abordo;     ///< pasajeros que ya subieron

    public:
        /**
         * @param _capacidad asientos totales (asegurese de que sea > 0).
         * @param _id identificador con el que el jugador selecciona el vehiculo.
         */
        Vehiculo(int _orientacion, std::string _color, int _posX, int _posY,
                 int _largo, int _ancho, int _capacidad = 1, int _id = 0);
        /** @brief Destructor virtual: se borran vehiculos a traves de Vehiculo*. */
        virtual ~Vehiculo();

        /** @brief Indica si todos los asientos estan ocupados. */
        bool estaLleno() const;
        /**
         * @brief Sube un pasajero si es del color del vehiculo y hay asientos libres.
         * @return true si el pasajero subio.
         */
        bool subirPasajeros(const Pasajero &pasajero);

        /** @brief Tipo de vehiculo ("CARRO" o "BUS"), lo define cada hija. */
        virtual std::string getTipo() const = 0;
        /** @brief Asientos totales. */
        virtual int getCapacidad() const;

        int getId() const;
        /** @brief Pasajeros que ya subieron. */
        int getOcupados() const;
        int getPositionX() const;
        int getPositionY() const;
        int getLargo() const;
        int getAncho() const;
        std::string getColor() const;
        int getOrientacion() const;

        void setPositionX(double nuevaPosX);
        void setPositionY(double nuevaPosY);
        /** @brief Suma un pasajero a bordo (sin validar; use subirPasajeros). */
        void setAbordo();
};

#endif

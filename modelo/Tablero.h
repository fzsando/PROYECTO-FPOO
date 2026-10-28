#ifndef TABLERO_H
#define TABLERO_H

#include <vector>
#include "Vehiculo.h"

class Tablero {
private:
    int filas;
    int columnas;
    std::vector<Vehiculo*> vehiculos;

public:
    Tablero(int filas, int columnas);

    bool agregarVehiculo(Vehiculo* v);
    bool hayColision(const Vehiculo* v) const;
    bool moverVehiculo(int id);
    bool estaFuera(const Vehiculo* v) const;

    int getFilas() const;
    int getColumnas() const;
};

#endif
#ifndef TABLERO_H
#define TABLERO_H

#include <vector>
#include "Vehiculo.h"

class Tablero {
private:
    int filas;
    int columnas;
    std::vector<Vehiculo*> vehiculos;
    std::vector<std::vector<Vehiculo*>>grid;

public:
    Tablero(int filas, int columnas);

    bool addVehiculoVector(Vehiculo* v);
    bool addVehiculoGrid(const std::vector<Vehiculo*> &vehiculos);
    bool puedeMover(const Vehiculo* v);
    void Tablero::eliminarVehiculo(const Vehiculo* v);

    int getFilas() const;// es util conocer las filas y las columnas? 
    int getColumnas() const; 
    std::vector<Vehiculo*> getVvehiculos();

    //Vehiculo* puedeMover(bool confirmacionMov);
    //bool estaFuera(const Vehiculo* v) const;
    //bool hayColision(const Vehiculo* v) const;
};

#endif

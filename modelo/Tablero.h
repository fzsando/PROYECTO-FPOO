#ifndef TABLERO_H
#define TABLERO_H

#include <vector>
#include "Vehiculo.h"
#include "Vvehiculos.h"

class Tablero {
private:
    int filas;
    int columnas;
    std::vector<std::vector<Vehiculo*>>grid;

public:
    Tablero(int filas, int columnas);

    void addVehiculoGrid(const std::vector<Vehiculo*> &vehiculos);
    bool puedeMover(const Vehiculo* v);
    void avanceVehiculo(const Vehiculo* v);
    void eliminarVehiculo(const Vehiculo* v);

    int getFilas() const;// es util conocer las filas y las columnas? 
    int getColumnas() const; 

    //Vehiculo* puedeMover(bool confirmacionMov);
    //bool estaFuera(const Vehiculo* v) const;
    //bool hayColision(const Vehiculo* v) const;
};

#endif

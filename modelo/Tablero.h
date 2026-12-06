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
    Vvehiculos listaVehiculos;

    void colocarEnGrid(Vehiculo* v);
    void quitarDeGrid(const Vehiculo* v);

public:
    Tablero(int filas, int columnas);
    ~Tablero();

    void agregarVehiculo(Vehiculo* v);
    void addVehiculoGrid(const std::vector<Vehiculo*>& vehiculos);
    bool puedeMover(const Vehiculo* v);
    void avanceVehiculo(const Vehiculo* v);
    void eliminarVehiculo(const Vehiculo* v);
    
// 0 = no existe, 1 = bloqueado, 2 = se detuvo antes de chocar,
    // 3 = sin zona libre, 4 = salio del tablero y se estaciona
    int moverVehiculo(int id, bool hayZonaLibre, Vehiculo*& saliente);
    
    int getFilas() const;// es util conocer las filas y las columnas? 
    int getColumnas() const; 
    const std::vector<Vehiculo*>& getVehiculos() const;

    //Vehiculo* puedeMover(bool confirmacionMov);
    //bool estaFuera(const Vehiculo* v) const;
    //bool hayColision(const Vehiculo* v) const;
};

#endif

#ifndef VVEHICULO_H
#define VVEHICULO_H
#include <vector>
#include "Vehiculo.h"

class Vvehiculos {
    private: 
        std::vector<Vehiculo*> vehiculos;
    public:
        void addVehiculoVector(Vehiculo* v);
        std::vector<Vehiculo*>& getVvehiculos();
        void eliminarVehiculo(Vehiculo* v);
};  
#endif 
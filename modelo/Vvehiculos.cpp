#include "Vvehiculos.h"
#include <algorithm>

void Vvehiculos::addVehiculoVector(Vehiculo* v){
    vehiculos.push_back(v);
}
std::vector<Vehiculo*>& Vvehiculos::getVvehiculos(){
     return vehiculos;
}

void Vvehiculos::eliminarVehiculo(Vehiculo* v){//eliminara el vehiculo del vector una vez se cte la capacidad
    auto it = std::find(vehiculos.begin(), vehiculos.end(), v);
    if (it != vehiculos.end()) {
        vehiculos.erase(it);
    }
}



#include "ZonaParqueo.h"
#include "Vehiculo.h"

ZonaParqueo::ZonaParqueo() {
    vehiculo = nullptr;
}

bool ZonaParqueo::estaLibre() {
    return vehiculo == nullptr;
}

bool ZonaParqueo::estacionarVehiculo(Vehiculo* vehiculo) {
    if (estaLibre() && vehiculo != nullptr) {
        this->vehiculo = vehiculo;
        return true;
    }

    return false;
}

Vehiculo* ZonaParqueo::getVehiculo() {
    return vehiculo;
}

void ZonaParqueo::liberarZona() {
    vehiculo = nullptr;
}

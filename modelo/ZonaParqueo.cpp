
#include "ZonaParqueo.h"

ZonaParqueo::ZonaParqueo(int numero) {
    this->numero = numero;
    vehiculo = nullptr;
}

bool ZonaParqueo::estaLibre() {
    return vehiculo == nullptr;
}

void ZonaParqueo::ocupar(Vehiculo* v) {
    if (estaLibre() && v != nullptr) {
        vehiculo = v;
    }
}

void ZonaParqueo::liberar() {
    vehiculo = nullptr;
}

Vehiculo* ZonaParqueo::getVehiculo() {
    return vehiculo;
}

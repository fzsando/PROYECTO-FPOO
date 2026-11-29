#include "ZonaParqueo.h"

ZonaParqueo::ZonaParqueo(int numero) {
    this->numero = numero;
    vehiculo = nullptr;
}

bool ZonaParqueo::estaLibre() const {
    return vehiculo == nullptr;
}

bool ZonaParqueo::ocupar(Vehiculo* v) {
    if (estaLibre() && v != nullptr) {
        vehiculo = v;
        return true;
    }
    return false;
}

void ZonaParqueo::liberar() {
    vehiculo = nullptr;
}

Vehiculo* ZonaParqueo::getVehiculo() const {
    return vehiculo;
}

int ZonaParqueo::getNumero() const {
    return numero;
}

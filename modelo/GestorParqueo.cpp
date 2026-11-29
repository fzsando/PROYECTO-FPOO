#include "GestorParqueo.h"
#include "Vehiculo.h"

GestorParqueo::GestorParqueo() {
    for (int i = 0; i < NUM_ZONAS; i++) {
        zonas[i] = ZonaParqueo(i + 1);
    }
}

bool GestorParqueo::hayZonaLibre() const {
    return cantidadOcupadas() < NUM_ZONAS;
}

bool GestorParqueo::todasOcupadas() const {
    return cantidadOcupadas() == NUM_ZONAS;
}

int GestorParqueo::cantidadOcupadas() const {
    int ocupadas = 0;
    for (int i = 0; i < NUM_ZONAS; i++) {
        if (!zonas[i].estaLibre()) {
            ocupadas++;
        }
    }
    return ocupadas;
}

bool GestorParqueo::estacionar(Vehiculo* v) {
    if (v == nullptr) {
        return false;
    }
    for (int i = 0; i < NUM_ZONAS; i++) {
        if (zonas[i].estaLibre()) {
            return zonas[i].ocupar(v);
        }
    }
    return false;
}

bool GestorParqueo::liberar(const Vehiculo* v) {
    if (v == nullptr) {
        return false;
    }
    for (int i = 0; i < NUM_ZONAS; i++) {
        if (zonas[i].getVehiculo() == v) {
            zonas[i].liberar();
            return true;
        }
    }
    return false;
}

Vehiculo* GestorParqueo::buscarVehiculoParaColor(const std::string& color) const {
    if (color.empty()) {
        return nullptr;
    }
    for (int i = 0; i < NUM_ZONAS; i++) {
        Vehiculo* v = zonas[i].getVehiculo();
        if (v != nullptr && v->getColor() == color && !v->estaLleno()) {
            return v;
        }
    }
    return nullptr;
}

bool GestorParqueo::hayVehiculoConAsientos() const {
    for (int i = 0; i < NUM_ZONAS; i++) {
        Vehiculo* v = zonas[i].getVehiculo();
        if (v != nullptr && !v->estaLleno()) {
            return true;
        }
    }
    return false;
}

ZonaParqueo* GestorParqueo::getZonas() {
    return zonas;
}

const ZonaParqueo* GestorParqueo::getZonas() const {
    return zonas;
}

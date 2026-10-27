#include "FilaEstatica.h"

void FilaEstatica::agregarPasajero(Pasajero pasajero) {
    pasajeros.push(pasajero);
}

bool FilaEstatica::estaVacia() {
    return pasajeros.empty();
}

Pasajero FilaEstatica::obtenerPrimerPasajero() {
    return pasajeros.front();
}

void FilaEstatica::eliminarPrimerPasajero() {
    if (!pasajeros.empty()) {
        pasajeros.pop();
    }
}

int FilaEstatica::cantidadPasajeros() {
    return pasajeros.size();
}

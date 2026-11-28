#include "FilaEstatica.h"

void FilaEstatica::agregarPasajero(Pasajero pasajero) {
    pasajeros.push(pasajero);
}

Pasajero FilaEstatica::sacarPrimerPasajero() {
    if (!pasajeros.empty()) {
        Pasajero pasajero = pasajeros.front();
        pasajeros.pop();
        return pasajero;
    }

    return Pasajero("");
}

bool FilaEstatica::estaVacia() {
    return pasajeros.empty();
}

int FilaEstatica::cantidad() const {
    return pasajeros.size();
}

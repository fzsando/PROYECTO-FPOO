#include "FilaRotatoria.h"

FilaRotatoria::FilaRotatoria(int capacidad) {
    this->capacidad = capacidad;
    cantidad = 0;
    posicionEmbarque = 0;

    for (int i = 0; i < capacidad; i++) {
        pasajeros.push_back(Pasajero(""));
    }
}

bool FilaRotatoria::estaVacia() {
    return cantidad == 0;
}

bool FilaRotatoria::estaLlena() {
    return cantidad == capacidad;
}

int FilaRotatoria::getCantidad() {
    return cantidad;
}

void FilaRotatoria::agregarPasajero(Pasajero pasajero) {
    if (!estaLlena()) {
        for (int i = 0; i < capacidad; i++) {
            int posicion = (posicionEmbarque + i) % capacidad;

            if (pasajeros[posicion].getColor() == "") {
                pasajeros[posicion] = pasajero;
                cantidad++;
                return;
            }
        }
    }
}

Pasajero FilaRotatoria::obtenerPasajeroEmbarque() {
    return pasajeros[posicionEmbarque];
}

void FilaRotatoria::eliminarPasajeroEmbarque() {
    if (!estaVacia() &&
        pasajeros[posicionEmbarque].getColor() != "") {

        pasajeros[posicionEmbarque] = Pasajero("");
        cantidad--;
    }
}

void FilaRotatoria::girar() {
    posicionEmbarque = (posicionEmbarque + 1) % capacidad;
}

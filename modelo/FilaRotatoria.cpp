#include "FilaRotatoria.h"

FilaRotatoria::FilaRotatoria(int capacidad) {
    if (capacidad > 0) {
        this->capacidad = capacidad;
    } else {
        this->capacidad = 0;
    }

    cantidad = 0;
    posicionEmbarque = 0;

    for (int i = 0; i < this->capacidad; i++) {
        pasajeros.push_back(Pasajero(""));
    }
}

bool FilaRotatoria::estaVacia() const {
    return cantidad == 0;
}

bool FilaRotatoria::estaLlena() const {
    return cantidad == capacidad;
}

bool FilaRotatoria::agregarPasajero(Pasajero pasajero) {
    // un pasajero vacio no es un pasajero: no ocupa puesto
    if (pasajero.esVacio() || estaLlena()) {
        return false;
    }

    for (int i = 0; i < capacidad; i++) {
        int posicion = (posicionEmbarque + i) % capacidad;

        if (pasajeros[posicion].esVacio()) {
            pasajeros[posicion] = pasajero;
            cantidad++;
            return true;
        }
    }

    return false;
}

Pasajero FilaRotatoria::pasajeroEnEmbarque() const {
    if (capacidad > 0) {
        return pasajeros[posicionEmbarque];
    }

    return Pasajero("");
}

Pasajero FilaRotatoria::sacarPasajeroEnEmbarque() {
    if (capacidad > 0 && !pasajeros[posicionEmbarque].esVacio()) {
        Pasajero pasajero = pasajeros[posicionEmbarque];

        pasajeros[posicionEmbarque] = Pasajero("");
        cantidad--;

        return pasajero;
    }

    return Pasajero("");
}

void FilaRotatoria::rotar() {
    if (capacidad > 0) {
        posicionEmbarque = (posicionEmbarque + 1) % capacidad;
    }
}

vector<string> FilaRotatoria::colores() const {
    vector<string> resultado;
    for (const Pasajero& p : pasajeros) {
        resultado.push_back(p.getColor());
    }
    return resultado;
}

int FilaRotatoria::getPosicionEmbarque() const { return posicionEmbarque; }
int FilaRotatoria::getCapacidad() const { return capacidad; }
int FilaRotatoria::getCantidad() const { return cantidad; }

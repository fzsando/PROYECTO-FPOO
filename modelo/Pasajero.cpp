#include "Pasajero.h"

Pasajero::Pasajero(string color) {
    this->color = color;
}

string Pasajero::getColor() const {
    return color;
}

bool Pasajero::esVacio() const {
    return color.empty();
}

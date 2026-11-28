#include "Pasajero.h"

Pasajero::Pasajero(string color) {
    this->color = color;
}

string Pasajero::getColor() const {
    return color;
}

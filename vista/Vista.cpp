#include "Vista.h"

void Vista::mostrarMensaje(string mensaje) {
    cout << mensaje << endl;
}

int Vista::pedirVehiculo() {
    int idVehiculo;
    cout << "Ingrese el ID del vehiculo a mover: ";
    cin >> idVehiculo;
    return idVehiculo;
}
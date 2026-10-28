#include <iostream>
#include "Pasajero.h"
#include "FilaEstatica.h"
#include "FilaRotatoria.h"

using namespace std;

int main() {
    Pasajero p1("Rojo");
    Pasajero p2("Azul");

    FilaEstatica fila;

    fila.agregarPasajero(p1);
    fila.agregarPasajero(p2);

    cout << "Cantidad: " << fila.cantidad() << endl;
    cout << "Primero: "
         << fila.sacarPrimerPasajero().getColor()
         << endl;

    cout << "Cantidad restante: "
         << fila.cantidad() << endl;

    FilaRotatoria rotatoria(2);

    cout << "Agregar rojo: "
         << rotatoria.agregarPasajero(p1) << endl;

    cout << "Agregar azul: "
         << rotatoria.agregarPasajero(p2) << endl;

    cout << "Fila llena: "
         << rotatoria.estaLlena() << endl;

    cout << "Agregar otro: "
         << rotatoria.agregarPasajero(p1) << endl;

    cout << "Pasajero en embarque: "
         << rotatoria.pasajeroEnEmbarque().getColor()
         << endl;

    rotatoria.rotar();

    cout << "Despues de rotar: "
         << rotatoria.pasajeroEnEmbarque().getColor()
         << endl;

    rotatoria.sacarPasajeroEnEmbarque();

    cout << "Cantidad despues de sacar: "
         << rotatoria.estaVacia() << endl;

    return 0;
}

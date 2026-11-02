#include "Vista.h"

void Vista::mostrarMensaje(string m) {
    cout << m << endl;
}

int Vista::pedirSeleccion() {
    int seleccion;
    cout << ">> ingrese el id del vehiculo a mover: ";
    cin >> seleccion;
    return seleccion;
}

void Vista::mostrarTablero(Tablero& t) {
    // falta imprimir la matriz del tablero
    cout << "\n[ tablero del juego ]" << endl;
}

void Vista::mostrarFilas(FilaEstatica& e, FilaRotatoria& r) {
    // falta imprimir los pasajeros
    cout << "[ filas de pasajeros ]" << endl;
}

void Vista::mostrarZonas(ZonaParqueo z[]) {
    // falta imprimir si estan libres u ocupadas
    cout << "[ zonas de parqueo ]" << endl;
}
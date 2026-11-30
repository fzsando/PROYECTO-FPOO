#include "Vista.h"
#include "../modelo/FilaEstatica.h"
#include "../modelo/FilaRotatoria.h"
#include "../modelo/GestorParqueo.h"
#include "../modelo/Vehiculo.h"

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
    cout << "[ filas de pasajeros ]" << endl;

    // la rotatoria: [ ] = puesto libre, el puesto en embarque se marca con >
    cout << "rotatoria: ";
    vector<string> colores = r.colores();
    for (int i = 0; i < (int)colores.size(); i++) {
        string texto = colores[i].empty() ? "libre" : colores[i];
        if (i == r.getPosicionEmbarque()) {
            cout << ">" << texto << "< ";
        } else {
            cout << "[" << texto << "] ";
        }
    }
    cout << "  (> = embarque)" << endl;
    cout << "estatica: quedan " << e.cantidad() << " pasajeros esperando" << endl;
}

void Vista::mostrarZonas(ZonaParqueo z[]) {
    cout << "[ zonas de parqueo ]" << endl;
    for (int i = 0; i < GestorParqueo::NUM_ZONAS; i++) {
        cout << "zona " << z[i].getNumero() << ": ";
        if (z[i].estaLibre()) {
            cout << "libre" << endl;
        } else {
            Vehiculo* v = z[i].getVehiculo();
            cout << v->getTipo() << " #" << v->getId() << " " << v->getColor()
                 << " (" << v->getOcupados() << "/" << v->getCapacidad() << ")" << endl;
        }
    }
}

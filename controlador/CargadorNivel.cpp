#include "CargadorNivel.h"
#include "../modelo/Carro.h"
#include "../modelo/Bus.h"
#include <fstream>
#include <sstream>

bool CargadorNivel::cargar(string rutaArchivo, IVista* vista, Tablero*& tablero, FilaEstatica& filaEstatica, FilaRotatoria*& filaRotatoria) {
    ifstream archivo(rutaArchivo);
    string linea, palabraClave;

    if (!archivo.is_open()) {
        if (vista != nullptr) vista->mostrarMensaje("error: no se pudo abrir " + rutaArchivo);
        return false;
    }

    if (vista != nullptr) vista->mostrarMensaje("=== cargando nivel ===");

    while (getline(archivo, linea)) {
        if (linea.empty()) continue;

        stringstream ss(linea);
        ss >> palabraClave;

        if (palabraClave == "TABLERO") {
            int filas, columnas;
            ss >> filas >> columnas;
            if (vista != nullptr) vista->mostrarMensaje("- tablero detectado");

            tablero = new Tablero(filas, columnas);

        } else if (palabraClave == "ROTATORIA") {
            int capacidad;
            ss >> capacidad;
            if (vista != nullptr) vista->mostrarMensaje("- fila rotatoria detectada");

            filaRotatoria = new FilaRotatoria(capacidad);

        } else if (palabraClave == "VEHICULO") {
            int id, largoTxt, capTxt;
            double x, y;
            string tipo, color, direccion;

            ss >> id >> tipo >> color >> x >> y >> direccion >> largoTxt >> capTxt;

            int orientacion = 1;
            if (direccion == "ABAJO") orientacion = 2;
            else if (direccion == "IZQUIERDA") orientacion = 3;
            else if (direccion == "DERECHA") orientacion = 4;

            Vehiculo* nuevoVehiculo = nullptr;

            if (tipo == "CARRO") {
                nuevoVehiculo = new Carro(orientacion, color, x, y, capTxt, id);
            } else if (tipo == "BUS") {
                nuevoVehiculo = new Bus(orientacion, color, x, y, capTxt, id);
            }

            if (tablero != nullptr && nuevoVehiculo != nullptr) {
                tablero->agregarVehiculo(nuevoVehiculo);
            }

            if (vista != nullptr) vista->mostrarMensaje("- vehiculo creado: " + tipo + " " + color);

        } else if (palabraClave == "PASAJEROS") {
            // titulo de seccion en el archivo
        } else {
            string colorPasajero = palabraClave;
            int cantidad;
            ss >> cantidad;

            for (int i = 0; i < cantidad; i++) {
                Pasajero p(colorPasajero);
                filaEstatica.agregarPasajero(p);
            }
        }
    }
    archivo.close();
    return true;
}
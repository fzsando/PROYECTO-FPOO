#include "CargadorNivel.h"
#include <fstream>
#include <sstream>

bool CargadorNivel::cargar(string rutaArchivo, Vista& vista, FilaEstatica& filaEstatica, FilaRotatoria*& filaRotatoria) {
    ifstream archivo(rutaArchivo);
    string linea, palabraClave;

    if (!archivo.is_open()) {
        vista.mostrarMensaje("Error: No se pudo abrir el archivo " + rutaArchivo);
        return false;
    }

    vista.mostrarMensaje("=== CARGANDO NIVEL ===");

    while (getline(archivo, linea)) {
        if (linea.empty()) continue;

        stringstream ss(linea);
        ss >> palabraClave;

        if (palabraClave == "TABLERO") {
            int filas, columnas;
            ss >> filas >> columnas;
            vista.mostrarMensaje("- Tablero detectado: " + to_string(filas) + "x" + to_string(columnas));
            // ESPACIO PARA INTEGRANTE 2: Crear objeto Tablero
            
        } else if (palabraClave == "ROTATORIA") {
            int capacidad;
            ss >> capacidad;
            vista.mostrarMensaje("- Fila rotatoria detectada, capacidad: " + to_string(capacidad));
            
            
            filaRotatoria = new FilaRotatoria(capacidad);
            
        } else if (palabraClave == "VEHICULO") {
            int id, x, y, largo, capacidad;
            string tipo, color, direccion;
            ss >> id >> tipo >> color >> x >> y >> direccion >> largo >> capacidad;
            vista.mostrarMensaje("- Vehiculo detectado: " + tipo + " " + color);
            // ESPACIO PARA INTEGRANTE 2: Crear objetos Carro o Bus
            
        } else if (palabraClave == "PASAJEROS") {
            vista.mostrarMensaje("- Lista de pasajeros:");
        } else {
            string colorPasajero = palabraClave;
            int cantidad;
            ss >> cantidad;
            vista.mostrarMensaje("  -> Agregando " + to_string(cantidad) + " pasajeros de color " + colorPasajero);
            
            for (int i = 0; i < cantidad; i++) {
                Pasajero p(colorPasajero);
                filaEstatica.agregarPasajero(p);
            }
        }
    }
    archivo.close();
    return true;
}
#include "Controlador.h"

Controlador::Controlador(IVista* v) : vista(v) {
    tablero = nullptr;
    filaRotatoria = nullptr;
}

void Controlador::iniciarJuego() {
    vista->mostrarMensaje("===============================");
    vista->mostrarMensaje("  bienvenido a bus fever party ");
    vista->mostrarMensaje("===============================");
    
    bool exito = cargador.cargar("niveles/nivel1.txt", vista, tablero, filaEstatica, filaRotatoria);
    
    if (!exito) {
        vista->mostrarMensaje("no se pudo iniciar el juego");
        return; 
    }

    // la rotatoria arranca llena con los primeros pasajeros de la estatica
    ciclo.llenarRotatoria(filaEstatica, *filaRotatoria);

    vista->mostrarMensaje("\nnivel cargado. empezando partida...\n");
    
    bool juegoTerminado = false;

    while (!juegoTerminado) {
        
        // se descomentara cuando la vista este completa
        // vista->mostrarTablero(*tablero); 
        // vista->mostrarFilas(filaEstatica, *filaRotatoria);
        
        int idSeleccionado = vista->pedirSeleccion();
        procesarSeleccion(idSeleccionado);
        cicloAbordaje();

        if ( hayVictoria() ) {
            vista->mostrarMensaje("\nfelicidades. ganaste.");
            juegoTerminado = true;
        } 
        else if ( hayDerrota() ) {
            vista->mostrarMensaje("\ntrafico bloqueado. perdiste.");
            juegoTerminado = true;
        }
        
        // simular fin de turno temporalmente
        vista->mostrarMensaje("turno terminado");
        juegoTerminado = true; 
    }
}

void Controlador::procesarSeleccion(int id) {
    // falta pasarle el id a la funcion de mover
}

bool Controlador::moverVehiculo(int id) {
    // llamar al tablero cuando se termine
    return true;
}

void Controlador::cicloAbordaje() {
    if (filaRotatoria == nullptr) return;

    ResultadoAbordaje r = ciclo.ejecutar(filaEstatica, *filaRotatoria, parqueo,
                                         [this]() { refrescarFilasYZonas(); });

    if (r.abordaron > 0) {
        vista->mostrarMensaje("abordaron " + to_string(r.abordaron) + " pasajeros");
    }
    // los vehiculos llenos ya salieron de su zona; el controlador los borra
    for (Vehiculo* v : r.despachados) {
        vista->mostrarMensaje("vehiculo " + to_string(v->getId()) + " (" + v->getColor() +
                              ") se lleno y dejo la zona libre");
        delete v;
    }
}

bool Controlador::hayVictoria() {
    if (filaRotatoria == nullptr) return false;
    return ciclo.hayVictoria(filaEstatica, *filaRotatoria);
}

bool Controlador::hayDerrota() {
    if (filaRotatoria == nullptr) return false;
    return ciclo.hayBloqueo(*filaRotatoria, parqueo);
}

void Controlador::refrescarFilasYZonas() {
    vista->mostrarFilas(filaEstatica, *filaRotatoria);
    vista->mostrarZonas(parqueo.getZonas());
}

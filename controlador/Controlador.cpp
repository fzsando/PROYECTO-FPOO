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
    // falta logica de abordar automatica
    vista->mostrarMensaje("iniciando ciclo de abordaje automatico...");
}

bool Controlador::hayVictoria() {
    // falta chequear si todos abordaron
    return false;
}

bool Controlador::hayDerrota() {
    // falta chequear si hubo bloqueo
    return false;
}
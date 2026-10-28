#include "Controlador.h"

Controlador::Controlador(IVista* v) : vista(v) {
    filaRotatoria = nullptr;
}

void Controlador::iniciarJuego() {
    vista->mostrarMensaje("===============================");
    vista->mostrarMensaje("  BIENVENIDO A BUS FEVER PARTY ");
    vista->mostrarMensaje("===============================");
    
    bool exito = cargador.cargar("niveles/nivel1.txt", *(Vista*)vista, filaEstatica, filaRotatoria);
    
    if (!exito) {
        vista->mostrarMensaje("No se pudo iniciar el juego.");
        return; 
    }

    vista->mostrarMensaje("\n¡Nivel cargado! Empezando partida...\n");
    
    bool juegoTerminado = false;

    while (!juegoTerminado) {
        
        int idSeleccionado = vista->pedirSeleccion();
        procesarSeleccion(idSeleccionado);
        cicloAbordaje();

        if ( hayVictoria() ) {
            vista->mostrarMensaje("\n¡Felicidades! Todos los pasajeros abordaron. ¡GANASTE!");
            juegoTerminado = true;
        } 
        else if ( hayDerrota() ) {
            vista->mostrarMensaje("\n¡Tráfico bloqueado! Ya nadie puede abordar. ¡PERDISTE!");
            juegoTerminado = true;
        }
        
        // BORRAR LUEGO: solo para probar que el while no se quede infinito
        vista->mostrarMensaje("Turno terminado. (Simulacion)");
        juegoTerminado = true; 
    }
}

void Controlador::procesarSeleccion(int id) {
    // Pendiente: pasarle el id al metodo moverVehiculo
}

bool Controlador::moverVehiculo(int id) {
    // Tengo que llamar a tablero.moverVehiculo(id) apenas lo integre
    return true;
}

void Controlador::cicloAbordaje() {
    // TODO: Tengo que hacer la logica para que los pasajeros aborden solos si coinciden los colores
    vista->mostrarMensaje("Iniciando ciclo de abordaje automatico...");
}

bool Controlador::hayVictoria() {
    // Me falta validar si ya no quedan pasajeros en la estatica ni rotatoria
    return false;
}

bool Controlador::hayDerrota() {
    // Falta validar si los 4 parqueos estan llenos y no coincide ningun color
    return false;
}
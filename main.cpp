#include "vista/VistaGrafica.h"
#include "controlador/Controlador.h"
#include "graphics/PantallaMenu.h"

// Flujo del programa:
//   menu principal -> partida (desde el nivel elegido) -> de vuelta al menu.
// Al terminar una partida (victoria, derrota o Escape) se vuelve al menu.
// Si el jugador cierra una ventana con la X, o elige Salir, el programa termina.
int main() {
    const int cantidadNiveles = 3;  // niveles/nivel1.txt ... nivel3.txt (ver Controlador)
    PantallaMenu menu(cantidadNiveles);

    while (true) {
        ResultadoMenu opcion = menu.mostrar();
        if (!opcion.jugar) break;

        // Cada partida abre su propia ventana y la cierra al salir de este bloque.
        VistaGrafica vistaGui;
        Controlador juego(&vistaGui);
        juego.iniciarJuego(opcion.nivel);

        if (!vistaGui.estaActiva()) break;  // cerraron la ventana del juego
    }
    return 0;
}

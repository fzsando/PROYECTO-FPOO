#include "vista/VistaGrafica.h"
#include "controlador/Controlador.h"

int main() {
    VistaGrafica vistaGui;
    Controlador juego(&vistaGui);
    juego.iniciarJuego();
    return 0;
}
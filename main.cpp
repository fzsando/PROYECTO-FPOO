#include "vista/Vista.h"
#include "controlador/Controlador.h"

int main() {
    // iniciamos el juego con la vista y el controlador
    Vista vistaConsola;
    Controlador juego(&vistaConsola);
    
    juego.iniciarJuego();
    
    return 0;
}
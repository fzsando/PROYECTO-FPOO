#pragma once
#include "Boton.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

// Lo que el menu le devuelve al resto del programa.
struct ResultadoMenu {
    bool jugar = false;  // false = el jugador eligio Salir o cerro la ventana
    int nivel = 1;       // nivel elegido (1, 2 o 3)
};

// Menu principal: Iniciar, Seleccionar nivel y Salir.
// Igual que PantallaJuego, la vista NO decide nada del juego: solo muestra
// los botones y devuelve lo que el jugador eligio.
class PantallaMenu {
public:
    explicit PantallaMenu(int cantidadNiveles = 3);

    // Abre la ventana del menu y espera hasta que el jugador decida.
    ResultadoMenu mostrar();

private:
    enum class Vista { Principal, Niveles };
    enum class Accion { Iniciar, ElegirNivel, Salir, Jugar, Volver };

    struct Opcion {
        Boton boton;
        Accion accion;
        int nivel;
    };

    void armarBotones(Vista vista);

    int cantidadNiveles;
    std::vector<Opcion> opciones;
};

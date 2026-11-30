#ifndef CONTROLADOR_H
#define CONTROLADOR_H

#include "../vista/IVista.h"
#include "CargadorNivel.h"
#include "CicloAbordaje.h"
#include "../modelo/Tablero.h"
#include "../modelo/FilaEstatica.h"
#include "../modelo/FilaRotatoria.h"
#include "../modelo/GestorParqueo.h"
#include <string>
#include <vector>

class Controlador {
private:
    Tablero* tablero;
    FilaEstatica filaEstatica;
    FilaRotatoria* filaRotatoria;
    GestorParqueo parqueo;
    CicloAbordaje ciclo;
    IVista* vista;
    CargadorNivel cargador;

    std::vector<std::string> rutasNiveles;
    int nivelActual;

    void limpiarNivel();
    void refrescarVista();
    bool jugarNivel(const std::string& rutaNivel);

public:
    Controlador(IVista* v);
    ~Controlador();

    void iniciarJuego(int nivelInicial = 1);
    void procesarSeleccion(int id);
    bool moverVehiculo(int id);
    void cicloAbordaje();
    bool hayVictoria();
    bool hayDerrota();
};

#endif
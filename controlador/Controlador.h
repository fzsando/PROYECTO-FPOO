#ifndef CONTROLADOR_H
#define CONTROLADOR_H

#include "../vista/IVista.h"
#include "CargadorNivel.h"
#include "../modelo/Tablero.h"
#include "../modelo/FilaEstatica.h"
#include "../modelo/FilaRotatoria.h"
#include "../modelo/ZonaParqueo.h"
#include <string>
#include <vector>

class Controlador {
private:
    Tablero* tablero;
    FilaEstatica filaEstatica;
    FilaRotatoria* filaRotatoria;
    ZonaParqueo zonas[4];
    IVista* vista;
    CargadorNivel cargador;

    std::vector<std::string> rutasNiveles;
    int nivelActual;

    void limpiarNivel();
    void llenarRotatoriaDesdeEstatica();
    void refrescarVista();
    int buscarZonaLibre();
    bool jugarNivel(const std::string& rutaNivel);

public:
    Controlador(IVista* v);
    ~Controlador();

    void iniciarJuego();
    void procesarSeleccion(int id);
    bool moverVehiculo(int id);
    void cicloAbordaje();
    void liberarZonasLlenas();
    bool hayVictoria();
    bool hayDerrota();
};

#endif
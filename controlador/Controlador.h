#ifndef CONTROLADOR_H
#define CONTROLADOR_H

#include "../vista/IVista.h"
#include "CargadorNivel.h"
#include "../modelo/Tablero.h"
#include "../modelo/FilaEstatica.h"
#include "../modelo/FilaRotatoria.h"
#include "../modelo/ZonaParqueo.h"

class Controlador {
private:
    Tablero* tablero; // puntero porque el tablero cambia segun el nivel
    FilaEstatica filaEstatica;
    FilaRotatoria* filaRotatoria;
    ZonaParqueo zonas[4];
    IVista* vista; 
    CargadorNivel cargador;

public:
    Controlador(IVista* v); 
    void iniciarJuego();
    void procesarSeleccion(int id);
    bool moverVehiculo(int id);
    void cicloAbordaje();
    bool hayVictoria();
    bool hayDerrota();
};
#endif
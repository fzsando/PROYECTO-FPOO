#ifndef CONTROLADOR_H
#define CONTROLADOR_H

#include "../vista/IVista.h"
#include "CargadorNivel.h"
#include "../modelo/Tablero.h"
#include "../modelo/FilaEstatica.h"
#include "../modelo/FilaRotatoria.h"
#include "../modelo/GestorParqueo.h"
#include "CicloAbordaje.h"

class Controlador {
private:
    Tablero* tablero; // puntero porque el tablero cambia segun el nivel
    FilaEstatica filaEstatica;
    FilaRotatoria* filaRotatoria;
    GestorParqueo parqueo;   // las 4 zonas de parqueo
    CicloAbordaje ciclo;     // regla de abordaje, victoria y bloqueo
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

private:
    void refrescarFilasYZonas();
};
#endif
#ifndef CONTROLADOR_H
#define CONTROLADOR_H

#include "../vista/IVista.h"
#include "CargadorNivel.h"
#include "../modelo/FilaEstatica.h"
#include "../modelo/FilaRotatoria.h"
#include "../modelo/ZonaParqueo.h"

class Controlador {
private:
    // TODO: Agregar el Tablero cuando el compañero lo suba
    FilaEstatica filaEstatica;
    FilaRotatoria* filaRotatoria;
    ZonaParqueo zonas[4]; // Manejo de los 4 espacios de parqueo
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
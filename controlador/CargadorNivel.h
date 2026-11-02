#ifndef CARGADORNIVEL_H
#define CARGADORNIVEL_H

#include <string>
#include "../modelo/Tablero.h"
#include "../modelo/FilaEstatica.h"
#include "../modelo/FilaRotatoria.h"
#include "../vista/IVista.h"

using namespace std;

class CargadorNivel {
public:
    // punteros para crear el tablero y la rotatoria 
    bool cargar(string rutaArchivo, IVista* vista, Tablero*& tablero, FilaEstatica& filaEstatica, FilaRotatoria*& filaRotatoria);
};

#endif
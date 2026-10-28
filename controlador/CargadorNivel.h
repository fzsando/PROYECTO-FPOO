#ifndef CARGADORNIVEL_H
#define CARGADORNIVEL_H

#include <string>
#include "../vista/Vista.h"
#include "../modelo/FilaEstatica.h"
#include "../modelo/FilaRotatoria.h"

using namespace std;

class CargadorNivel {
public:
    // pasamos la FilaEstatica (por referencia) y la FilaRotatoria (por puntero) para llenarlas al leer
    bool cargar(string rutaArchivo, Vista& vista, FilaEstatica& filaEstatica, FilaRotatoria*& filaRotatoria);
};

#endif
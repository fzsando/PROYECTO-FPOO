#ifndef VISTA_H
#define VISTA_H

#include "IVista.h"
#include <iostream>
#include <string>

using namespace std;

class Vista : public IVista {
public:
    void mostrarTablero(Tablero& t) override;
    void mostrarFilas(FilaEstatica& e, FilaRotatoria& r) override;
    void mostrarZonas(ZonaParqueo z[]) override;
    void mostrarMensaje(string m) override;
    int pedirSeleccion() override;
};

#endif